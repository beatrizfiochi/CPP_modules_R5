/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 14:42:07 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/07/12 15:50:51 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <climits>
#include <iomanip>
#include <cmath>


static bool isChar(const std::string &str) {
    if (str.length() == 1 && !std::isdigit(str[0]))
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
    if (!str.empty() && *end == '\0' && n >= INT_MIN && n <= INT_MAX)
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
    char *end;

    if (str == "nan" || str == "-inf" || str == "+inf" || str == "inf")
        return true;

    std::strtod(str.c_str(), &end);
    if (!str.empty() && *end == '\0')
        return true;

    return false;
}

static void convertFromChar(char c) {
    if (std::isprint(c))
        std::cout << "char: '" << c << "'\n";
    else
        std::cout << "char: Non displayable\n";
    std::cout << "int: " << static_cast<int>(c) << "\n";

    // std::ios_base& fixed( std::ios_base& str );
    // Sets the floatfield format flag for the str stream to fixed.
    

    // /*unspecified*/ setprecision( int n );
    // sets the precision parameter of the stream out or in to exactly n.
    
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "float: " << static_cast<float>(c) << "f\n";
    std::cout << "double: " << static_cast<double>(c) << "\n";
}

static void convertFromInt(int n) {
    if (n >= 0 && n <= 127) {
        if (std::isprint(n))
            std::cout << "char: '" << static_cast<char>(n) << "'\n";
        else
            std::cout << "char: Non displayable\n";
    } else
        std::cout << "char: impossible\n";
        
    std::cout << "int: " << n << "\n";

    std::cout << std::fixed << std::setprecision(1);
    std::cout << "float: " << static_cast<float>(n) << "f\n";
    std::cout << "double: " << static_cast<double>(n) << "\n";
}

static void convertFromDecimal(double fd) {
    bool outOfIntRange = std::isinf(fd) || std::isnan(fd)
        || fd < static_cast<double>(INT_MIN) || fd > static_cast<double>(INT_MAX);

    if (outOfIntRange) {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
    } else {
        int tmp = static_cast<int>(fd);

        if (tmp >= 0 && tmp <= 127) {
            if (std::isprint(tmp))
                std::cout << "char: '" << static_cast<char>(tmp) << "'\n";
            else
                std::cout << "char: Non displayable\n";
        } else
            std::cout << "char: impossible\n";

        std::cout << "int: " << tmp << "\n";
    }
    
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "float: " << static_cast<float>(fd) << "f\n";
    std::cout << "double: " << fd << "\n";
}

void ScalarConverter::convert(const std::string &str) {
    if (isChar(str))
        convertFromChar(str[0]);
    else if (isInt(str)) {
        int n = std::atoi(str.c_str());
        convertFromInt(n);
    } else if (isFloat(str)) {
        std::string tmp = str;
        tmp.erase(tmp.length() - 1);

        double fd = std::strtod(tmp.c_str(), NULL);
        convertFromDecimal(fd);
    } else if (isDouble(str)) {
        std::string tmp = str;
        double fd = std::strtod(tmp.c_str(), NULL);
        convertFromDecimal(fd);
    }
    else
        std::cout << "Error: invalid input\n";
}
