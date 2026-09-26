/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:41:08 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 23:05:13 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>
#include "Date.hpp"

class BitcoinExchange {
    public:
        BitcoinExchange();
        ~BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);

        void loadDatabase(const std::string &filename);
        bool isDbLoaded(void);

        // Returns the exchange rate for the given date. If the date is not found,
        //   it returns the exchange rate for the closest previous date. If there
        //   is no previous date, it returns -1.
        double getExchangeRate(const Date &date) const;
    private:
        bool processDbLine(const std::string &line);
        std::map<Date, double> exchangeRates;
};

#endif
