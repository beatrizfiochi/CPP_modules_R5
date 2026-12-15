/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 09:59:31 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/12/14 18:07:32 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <cctype>
#include <stdexcept>
#include <climits>
#include <sstream>

// The overflow check computes in long and compares with INT_MIN/INT_MAX
// That only works if long is bigger than int: otherwise, stop at compile time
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

// Evaluates the expression and returns the result
int RPN::calculate(const std::string &input) {
    // Reset: std::stack has no clear(), so assign an empty stack.
    operands = std::stack<int, std::list<int> >();

    // validate format
    std::istringstream stream(input);
    std::string token;
    while (stream >> token) {
        if (token.size() != 1)
            throw std::runtime_error("Error");

        char c = token[0];
        if (std::isdigit(static_cast<unsigned char>(c)))
            operands.push(c - '0');
        else if (is_op(c))
            apply_operator(c);
        else
            throw std::runtime_error("Error");
    }

    // exactly 1 number must remain ("1 2" leaves 2 -> Error).
    // It also protects the top() below: top() on an empty stack is undefined behavior
    if (operands.size() != 1)
        throw std::runtime_error("Error");

    return operands.top();
}

bool RPN::is_op(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Pops 2 numbers, applies the operator and pushes the result
void RPN::apply_operator(char op) {
    // an operator needs 2 numbers
    if (operands.size() < 2)
        throw std::runtime_error("Error");

    // LIFO: the first one out is the RIGHT operand
    int right = operands.top();
    operands.pop();

    int left = operands.top();
    operands.pop();

    // Computed in long so an int overflow cannot happen during the operation
    // The cast comes BEFORE the operation: left * right in int could overflow (undefined behavior)
    // Casting one operand is enough: the other is promoted to long automatically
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
        // Integer division
        // Division by zero is checked BEFORE dividing
        case '/':
            if (right != 0)
                result = static_cast<long>(left) / right;
            else
                throw std::runtime_error("Error");
            break;
        default:
            throw std::runtime_error("Error");
    }

    // The stack holds int: the result must fit before going back
    if (result < INT_MIN || result > INT_MAX)
        throw std::runtime_error("Error");

    operands.push(static_cast<int>(result));
}
