/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Date.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:39:10 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:40:00 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DATE_HPP
#define DATE_HPP

#include <string>

#define DATA_SEPARATOR '-'

class Date {
    public:
        Date();
        Date(int year, int month, int day);
        Date(std::string dateStr);
        ~Date();
        Date(const Date &other);
        Date &operator=(const Date &other);

        bool isValid() const;
        bool operator<(const Date &other) const;

    private:
        int year;
        int month;
        int day;
};

#endif
