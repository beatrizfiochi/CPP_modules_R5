/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:43:55 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:43:57 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <climits>

#include "RPN.hpp"

// push() rejects overflow by widening to long before range-checking, which
//   only works where long is actually wider than int
//   C++98 only guarantees LONG_MAX >= INT_MAX, so fail the build rather than
//   silently skipping the check.
#if LONG_MAX <= INT_MAX
# error "overflow guard requires long to be wider than int"
#endif

#define TOKEN_DIGITS "0123456789"
#define TOKEN_OPERATORS "+-*/"

RPN::RPN() {}

RPN::~RPN() {}

RPN::RPN(const RPN &other) : operands(other.operands) {}

RPN &RPN::operator=(const RPN &other) {
    if (this != &other) {
        this->operands = other.operands;
    }
    return *this;
}

bool RPN::push(const std::string &token) {
    // every token is one character.
    if (token.size() != 1) {
        return false;
    }
    if (std::string(TOKEN_DIGITS).find(token) != std::string::npos) {
        this->operands.push(token[0] - '0');
        return true;
    }
    if (std::string(TOKEN_OPERATORS).find(token) == std::string::npos) {
        return false;
    }

    // Special checks for operators: they need two operands, and division needs
    //   a non-zero right operand.
    if (this->operands.size() < 2) {
        return false;
    }

    // "a b -" means a - b, so the first value popped is the right operand.
    int right = this->operands.top();

    // Division by zero is undefined, so reject it.
    if ((token[0] == '/') && (right == 0)) {
        return false;
    }
    this->operands.pop();
    int left = this->operands.top();
    this->operands.pop();

    // Widening to long before the operation keeps every case in range: an int
    //   sum, difference, product or quotient always fits a 64-bit long, so
    //   INT_MIN / -1 and any oversized product become ordinary values the
    //   range check can reject instead of undefined behaviour.
    long wide;
    switch (token[0]) {
        case '+': wide = static_cast<long>(left) + right; break;
        case '-': wide = static_cast<long>(left) - right; break;
        case '*': wide = static_cast<long>(left) * right; break;
        case '/': wide = static_cast<long>(left) / right; break;
        default: return false;
    }
    if ((wide > INT_MAX) || (wide < INT_MIN)) {
        return false;
    }
    this->operands.push(static_cast<int>(wide));
    return true;
}

bool RPN::getResult(int &result) const {
    if (this->operands.size() != 1) {
        return false;
    }
    result = this->operands.top();
    return true;
}
