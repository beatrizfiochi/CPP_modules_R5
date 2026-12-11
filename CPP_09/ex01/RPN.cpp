/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 09:59:31 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/12/11 22:50:13 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <cctype>
#include <stdexcept>
#include <climits>

#if LONG_MAX <= INT_MAX
# error "overflow guard requires long to be wider than int"
#endif

RPN::RPN(void) {}

RPN::RPN(const RPN &other) : operands(other.operands) {}

RPN& RPN::operator = (const RPN &other) {
    if (this != &other)
        operands = other.operands;
    return *this;
}

RPN::~RPN(void) {}

int RPN::calculate(const std::string &input) {
    operands = std::stack<int, std::list<int> >();

    if (!is_valid_format(input))
        throw std::runtime_error("Error");

    for (size_t i = 0; i < input.size(); i += 2) {
        char c = input[i];
        if (std::isdigit(static_cast<unsigned char>(c)))
            operands.push(c - '0');
        else
            apply_operator(c);
    }

    if (operands.size() != 1)
        throw std::runtime_error("Error");

    return operands.top();
}

bool RPN::is_valid_format(const std::string &input) {
    if (input.size() % 2 == 0)
        return false;

    for (size_t i = 0; i < input.size(); i++) {
        if (i % 2 == 0) {
            if (!std::isdigit(static_cast<unsigned char>(input[i])) && !is_op(input[i]))
                return false;
        } else {
            if (input[i] != ' ')
                return false;
        }
    }
    return true;
}

bool RPN::is_op(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

void RPN::apply_operator(char op) {
    if (operands.size() < 2)
        throw std::runtime_error("Error");

    int right = operands.top();
    operands.pop();

    int left = operands.top();
    operands.pop();

    long result;

    switch (op) {
        case '+':
            result = static_cast<long>(left) + right;
            break;
        case '-':
            result = static_cast<long>(left) - right;
            break;
        case '*':
            result = static_cast<long>(left) * right;
            break;
        case '/':
            if (right != 0)
                result = static_cast<long>(left) / right;
            else
                throw std::runtime_error("Error");
            break;
        default:
            throw std::runtime_error("Error");
    }

    if (result < INT_MIN || result > INT_MAX)
        throw std::runtime_error("Error");

    operands.push(static_cast<int>(result));
}
