/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Date.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:40:25 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:58:47 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sstream>
#include "Date.hpp"

static bool toInt(const std::string &s, int &out) {
    // non-empty, digits only (rejects sign/ws/junk)
    if ((s.empty()) || (s.find_first_not_of("0123456789") != std::string::npos))
        return false;
    std::istringstream iss(s);
    iss >> out;
    return !iss.fail();
}

Date::Date() : year(-1), month(-1), day(-1) {}

Date::Date(int y, int m, int d) : year(y), month(m), day(d) {}

Date::Date(std::string dateStr) : year(-1), month(-1), day(-1) {
    std::string::size_type sep_pos = dateStr.find(DATA_SEPARATOR);
    if (sep_pos == std::string::npos)
        return;
    if (!toInt(dateStr.substr(0, sep_pos), this->year))
        return;

    std::string::size_type sep_pos2 = dateStr.find(DATA_SEPARATOR, sep_pos + 1);
    if (sep_pos2 == std::string::npos)
        return;
    if (!toInt(dateStr.substr(sep_pos + 1, sep_pos2 - sep_pos - 1), this->month))
        return;

    if (!toInt(dateStr.substr(sep_pos2 + 1), this->day))
        return;
}

Date::~Date() {}

Date::Date(const Date &other) : year(other.year), month(other.month), day(other.day) {}

Date &Date::operator=(const Date &other) {
    if (this != &other) {
        this->year = other.year;
        this->month = other.month;
        this->day = other.day;
    }
    return *this;
}

bool Date::isValid() const {
    if ((this->year < 0) || (this->month < 1) || (this->month > 12) || (this->day < 1)) {
        return false;
    }
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (this->month == 2 && ((this->year % 4 == 0 && this->year % 100 != 0) || (this->year % 400 == 0))) {
        daysInMonth[1] = 29; // Leap year
    }
    return this->day <= daysInMonth[this->month - 1];
}

bool Date::operator<(const Date &other) const {
    if (this->year != other.year)
        return this->year < other.year;
    if (this->month != other.month)
        return this->month < other.month;
    return this->day < other.day;
}
