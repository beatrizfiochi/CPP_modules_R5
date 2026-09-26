/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:43:23 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:43:38 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <list>
#include <stack>
#include <string>

class RPN {
    public:
        RPN();
        ~RPN();
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);

        // Add the token to the internal stack. It validates the token
        // Returns false if the token is not a single digit or one of "+-*/", if an operator
        //   has fewer than two operands, on a division by zero, or if the
        //   result would not fit in an int. Stop feeding tokens at the first
        //   false: the expression is not usable after one.
        bool push(const std::string &token);

        // Returns false unless exactly one value is left, i.e. the tokens seen
        //   so far form a complete expression: "" and "1 2" both fail here.
        bool getResult(int &result) const;

    private:
        // std::stack over std::list
        // stack is a container adaptor, so it can be backed by any container
        // Not selecting a container explicitly would default to std::deque
        std::stack<int, std::list<int> > operands;
};

#endif
