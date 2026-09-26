/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:37:38 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 23:08:04 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iomanip>
#include <iostream>
#include <fstream>
#include <sstream>

#include "BitcoinExchange.hpp"
#include "Date.hpp"

#define INPUT_SEPERATOR_STR " | "
#define INPUT_HEADER "date | value"

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cout << "Error: could not open file." << std::endl;
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cout << "Error: could not open file " << argv[1] << std::endl;
        return 1;
    }

    BitcoinExchange btc;
    if (!btc.isDbLoaded()) {
        return 1;
    }
    std::string line;
    // enough significant digits to print large results without scientific
    //   notation, while still trimming trailing zeros (no std::fixed)
    std::cout << std::setprecision(10);
    while (std::getline(file, line)) {
        // the header is optional: skip it if present
        if (line == INPUT_HEADER) {
            continue;
        }

        // Read date
        std::string::size_type sep_pos = line.find(INPUT_SEPERATOR_STR);
        if (sep_pos == std::string::npos) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string date = line.substr(0, sep_pos);
        Date d(date);
        if (!d.isValid()) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }

        // Read quantity
        std::string qnt = line.substr(sep_pos + std::string(INPUT_SEPERATOR_STR).size());
        double qnt_num = 0;
        std::istringstream iss(qnt);
        if (!(iss >> qnt_num) || !iss.eof()) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (qnt_num < 0) {
            std::cout << "Error: not a positive number." << std::endl;
            continue;
        } else if (qnt_num > 1000) {
            std::cout << "Error: too large a number." << std::endl;
            continue;
        }

        // Process
        double rate = btc.getExchangeRate(d);
        if (rate < 0) {
            std::cout << "Error: no exchange rate available for date " << date << std::endl;
            continue;
        }
        std::cout << date << " => " << qnt_num << " = " << (qnt_num * rate) << std::endl;
    }
    file.close();

    return 0;
}
