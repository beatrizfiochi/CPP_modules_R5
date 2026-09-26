/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:41:51 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 23:06:32 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fstream>
#include <iostream>
#include <sstream>
#include "BitcoinExchange.hpp"
#include "Date.hpp"

#define BTC_DATABASE_PATH "data.csv"
#define BTC_DATABASE_DATA_SEPARATOR ","

BitcoinExchange::BitcoinExchange() {
    this->loadDatabase(BTC_DATABASE_PATH);
}

BitcoinExchange::~BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) {
    this->exchangeRates = other.exchangeRates;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
    if (this != &other) {
        this->exchangeRates = other.exchangeRates;
    }
    return *this;
}

void BitcoinExchange::loadDatabase(const std::string &filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Error: could not open database file " << filename << std::endl;
        return;
    }
    std::string line;
    // ignore the first line (header)
    (void)std::getline(file, line);
    while (std::getline(file, line)) {
        if (!this->processDbLine(line)) {
            continue;
        }
    }
    file.close();
    return;
}

bool BitcoinExchange::isDbLoaded(void) {
    return (this->exchangeRates.size() > 0);
}

bool BitcoinExchange::processDbLine(const std::string &line) {
    // Read date
    std::string::size_type sep_pos = line.find(BTC_DATABASE_DATA_SEPARATOR);
    if (sep_pos == std::string::npos) {
        std::cout << "Error: bad input  (" << BTC_DATABASE_PATH << ") => " << line << std::endl;
        return false;
    }
    std::string date = line.substr(0, sep_pos);
    Date d(date);
    if (!d.isValid()) {
        std::cout << "Error: bad input  (" << BTC_DATABASE_PATH << ") => " << line << std::endl;
        return false;
    }

    // Read rate
    std::string rate_str = line.substr(sep_pos + std::string(BTC_DATABASE_DATA_SEPARATOR).size());
    double rate = 0;
    std::istringstream iss(rate_str);
    if (!(iss >> rate) || !iss.eof()) {
        std::cout << "Error: bad input => " << line << std::endl;
        return false;
    }
    if (rate < 0) {
        std::cout << "Error: not a positive number." << std::endl;
        return false;
    }
    this->exchangeRates[d] = rate;
    return true;
}

double BitcoinExchange::getExchangeRate(const Date &date) const {
    std::map<Date, double>::const_iterator it = this->exchangeRates.upper_bound(date);
    if (it == this->exchangeRates.begin())
        return -1; // No previous date available

    --it;
    return it->second;
}
