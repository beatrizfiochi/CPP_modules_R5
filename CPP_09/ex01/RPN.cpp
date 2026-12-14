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

    // format.
    if (!is_valid_format(input))
        throw std::runtime_error("Error");

    // Tokens are at even indexes (odd indexes are spaces)
    for (size_t i = 0; i < input.size(); i += 2) {
        char c = input[i];
        if (std::isdigit(static_cast<unsigned char>(c)))
            operands.push(c - '0');
        else
            apply_operator(c);
    }

    // exactly 1 number must remain ("1 2" leaves 2 -> Error).
    // It also protects the top() below: top() on an empty stack is undefined behavior
    if (operands.size() != 1)
        throw std::runtime_error("Error");

    return operands.top();
}

// Format: single-character tokens separated by exactly one space,
// no spaces at the start or the end
// the size is always odd
// (this also rejects the empty string and extra spaces like "1  2 +")
// Even index = digit or operator; odd index = space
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
