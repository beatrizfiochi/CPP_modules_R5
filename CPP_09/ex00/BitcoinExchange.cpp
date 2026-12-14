/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:09:26 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/12/14 18:03:08 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <sstream>
#include <cctype>

BitcoinExchange::BitcoinExchange(void) : exchange_rates() {}

// Loads the database once, when the object is created
BitcoinExchange::BitcoinExchange(const std::string &dataFile) {
    load_data(dataFile);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : exchange_rates(other.exchange_rates) {}

BitcoinExchange &BitcoinExchange::operator = (const BitcoinExchange &other) {
    if (this != &other)
        exchange_rates = other.exchange_rates;
    return *this;
}

BitcoinExchange::~BitcoinExchange(void) {}

// Reads the input file line by line
// The try/catch is INSIDE the loop: a bad line prints "Error: ..." and the next lines are still processed
void BitcoinExchange::process_file(const std::string &inputFile) const {
    std::ifstream file(inputFile.c_str());
    if (!file.is_open())
        throw std::runtime_error("could not open " + inputFile);

    int count_line = 0;
    std::string line;
    while (std::getline(file, line)) {
        count_line++;
        // Skip the header line
        if (line == "date | value")
            continue;
        try {
            process_line(line);
        } catch (const std::exception &e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }
    if (count_line == 0)
        throw std::runtime_error(inputFile + " is empty or unreadable.");
}

// Builds "message + number" (C++98 has no std::to_string)
static std::string to_string_msg(const std::string &message, int number)
{
    std::ostringstream stream;
    stream << message << number;
    return stream.str();
}

// Converts text to double. Returns false if it is not a number
// or if something is left after it (e.g. "47115.93abc")
static bool parse_double(const std::string &text, double &result)
{
    std::istringstream stream(text);

    if (!(stream >> result))
        return false;

    // Consumes the remaining whitespace
    stream >> std::ws;

    if (!stream.eof())
        return false;

    return true;
}

// Reads data.csv into the map. Any problem in the database stops the program
// (exception), because without a valid database no line can be answered
void BitcoinExchange::load_data(const std::string &dataFile) {
    std::ifstream data_base(dataFile.c_str());
    if (!data_base.is_open())
        throw std::runtime_error("could not open " + dataFile);

    std::string line;
    if (!std::getline(data_base, line))
        throw std::runtime_error(dataFile + " is empty or unreadable.");

    if (line != "date,exchange_rate") {
        throw std::runtime_error(dataFile + " has an invalid header.");
    }

    // Line counter for the error messages (line 1 is the header)
    int count_line = 1;
    while (std::getline(data_base, line)) {
        count_line++;

        // Split "date,rate" at the comma
        size_t position = line.find(',');

        if (position == std::string::npos)
            throw std::runtime_error(to_string_msg("invalid data. Line: ", count_line));

        std::string date = line.substr(0, position);
        std::string value_text = line.substr(position + 1);
        if (!is_valid_date(date))
            throw std::runtime_error(to_string_msg("invalid date. Line: ", count_line));

        double value;

        if (!parse_double(value_text, value))
            throw std::runtime_error(to_string_msg("invalid exchange data. Line: ", count_line));

        if (value < 0)
            throw std::runtime_error(to_string_msg("negative exchange data. Line: ", count_line));

        exchange_rates[date] = value;
    }

    if (exchange_rates.empty())
        throw std::runtime_error("data base is empty.");
}

// Handles one line "date | value": validates it, finds the rate and prints the result
// Every error is an exception, caught in process_file
void BitcoinExchange::process_line(const std::string &line) const {
    // Split at " | " (by position, so short lines like "2011-1-3 | 3" do not break substr)
    size_t position = line.find(" | ");
    if (position == std::string::npos)
        throw std::runtime_error("bad input => " + line);

    std::string date = line.substr(0, position);
    std::string value = line.substr(position + 3);

    if (!is_valid_date(date))
        throw std::runtime_error("bad input => " + line);

    double amount = convert_valid_value(value);

    double exchange_rate = search(date);

    std::cout << date << " => " << amount << " = " << exchange_rate * amount << std::endl;
}

// Leap year: divisible by 4 but not by 100, or divisible by 400
static bool is_leap(int year) {
    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

// Accepts only a real date in the format YYYY-MM-DD
bool BitcoinExchange::is_valid_date(const std::string &date) {
    // Format: exactly 10 characters, '-' at positions 4 and 7, digits everywhere else
    if (date.size() != 10)
        return false;

    if (date[4] != '-' || date[7] != '-')
        return false;

    // unsigned char cast: isdigit with a negative char is undefined behavior
    for (int i = 0; i <= 9; i++) {
        if (i == 4 || i == 7)
            continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }

    // Convert year, month and day to int
    std::string year_text = date.substr(0, 4);
    std::string month_text = date.substr(5, 2);
    std::string day_text = date.substr(8, 2);

    std::istringstream stream_y(year_text);
    int year;
    stream_y >> year;

    std::istringstream stream_m(month_text);
    int month;
    stream_m >> month;

    std::istringstream stream_d(day_text);
    int day;
    stream_d >> day;

    // The date must exist: month 1-12, day within the month (February 29 only in leap years)
    if (month < 1 || month > 12)
        return false;

    int max_days_monthly[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (is_leap(year))
        max_days_monthly[1] = 29;

    if (day < 1 || day > max_days_monthly[month - 1])
        return false;

    return true;
}

// Validates the amount: a double or positive integer between 0 and 1000.
// Only digits, '.' and '-' are allowed ("1e3" and "+5" are rejected here)
// '-' is allowed so that "-1" reaches the "not a positive number." message
double BitcoinExchange::convert_valid_value(const std::string &value) {
    if (value.find_first_not_of("0123456789.-") != std::string::npos)
        throw std::runtime_error("bad input => " + value);

    double amount;

    if (!parse_double(value, amount))
        throw std::runtime_error("bad input => " + value);

    if (amount < 0)
        throw std::runtime_error("not a positive number.");

    if (amount > 1000)
        throw std::runtime_error("too large a number.");

    return amount;
}

// Returns the rate of the date, or of the closest LOWER date
// upper_bound = first date AFTER 'date'; one step back (--it) = the date itself or the closest lower one
// If upper_bound is begin(), there is no lower date (e.g. 1500-01-01): --it would be undefined behavior
double BitcoinExchange::search(const std::string &date) const {
    std::map<std::string, double>::const_iterator it = exchange_rates.upper_bound(date);
    if (it == exchange_rates.begin())
        throw std::runtime_error("no exchange rate available => " + date);

    --it;
    return it->second;
}


