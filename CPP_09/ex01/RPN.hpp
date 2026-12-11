/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 09:59:34 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/12/11 12:34:55 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

# include <stack>
# include <list>
# include <string>

class RPN {
    public:
        RPN(void);
        RPN(const RPN &other);
        RPN& operator = (const RPN &other);
        ~RPN(void);

        int calculate(const std::string &input);

    private:
        std::stack<int, std::list<int> > operands;

        static bool is_valid_format(const std::string &input);
        static bool is_op(char c);
        void apply_operator(char op);
};

#endif
