/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 14:42:07 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/05/24 14:42:08 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <climits>


static bool isChar(const std::string &str) {
    if (str.length() == 1 && !str.isdigit(str[0]))
        return true;
    return false;
}

static bool isInt(const std::string &str) {
    char *end;
    long n;

    // strtol(s, &end, b) => s: the string
    // &end: where the conversion stopped (char*) -> stores the first char that not be converted
    // b: base of the integral value
    // returns a long int value or 0 if no valid conversion happens


    // c_str() returns a \0 terminated pointer to the char array storage of the string

    n = std::strtol(str.c_str(), &end, 10);
    if (*end == '\0' && n >= INT_MIN && n <= INT_MAX)
        return true;
    return false;
}

static bool isFloat(const std::string &str) {
    char *end;
    // strtof(str, endptr)
    // str: string || endptr: reference to an already allocated object of type char*
    // returns  the converted floating point number as a value of type float
    //  or 0 if no valid conversion happens

    if (str == "nanf" || str == "-inff" || str == "+inff" || str == "inff")
        return true;

    std::strtof(str.c_str(), &end);
    if (*end == 'f' && *(end + 1) == '\0')
        return true;


    return false;
}

static bool isDouble(const std::string &str) {
    
}

void ScalarConverter::convert(const std::string &str) {

}
