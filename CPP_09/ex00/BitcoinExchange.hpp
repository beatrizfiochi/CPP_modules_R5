/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:13:24 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/12/10 21:38:08 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

# include <string>
# include <map>

class BitcoinExchange {
    public:
        BitcoinExchange(void);
        BitcoinExchange(const std::string &dataFile);
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange& operator = (const BitcoinExchange &other);
        ~BitcoinExchange(void);

        void process_file(const std::string &inputFile) const;
    private:
        std::map<std::string, double> exchange_rates;

        void load_data(const std::string &dataFile);
        void process_line(const std::string &line) const;
        static bool is_valid_date(const std::string &date);
        static double convert_valid_value(const std::string &value);
        double search(const std::string &date) const;
};

#endif
