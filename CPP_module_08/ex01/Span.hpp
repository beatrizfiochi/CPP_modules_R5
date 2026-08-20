/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 18:15:18 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/08/20 18:47:11 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SPAN_HPP
# define SPAN_HPP

# include <iostream>
# include <vector>
# include <algorithm>
# include <exception>
# include <climits>

class Span {
    private:
        unsigned int N;
        std::vector<int> storage;
    public:
        Span(void);
        Span(unsigned int nbr);
        Span(const Span& other);
        Span& operator = (const Span& other);
        ~Span(void);

        void addNumber(int nbr);
        int shortestSpan(void) const;
        int longestSpan(void) const;

        template <typename T> void addNumber(T begin, T end) {
            unsigned int sizeToAdd = std::distance(begin, end);
            if (storage.size() + sizeToAdd > N)
                throw std::runtime_error("Error: not enough dpace on span");
            storage.insert(storage.end(), begin, end);
        }
};

#endif
