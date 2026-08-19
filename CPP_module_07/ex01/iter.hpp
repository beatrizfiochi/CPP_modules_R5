/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iter.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 17:01:12 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/07/16 18:23:35 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ITER_HPP
# define ITER_HPP

# include <iostream>
# include <cstddef>

template <typename T, typename F>
void iter(T *array, std::size_t const length, F f) {
    for (std::size_t i = 0; i < length; i++) {
        f(array[i]);
    }
}

template <typename T, typename F>
void iter(T const *array, std::size_t const length, F f) {
    for (std::size_t i = 0; i < length; i++) {
        f(array[i]);
    }
}

template<typename T>
void myPrint(T const& info)
{
	std::cout << info << "\n";
}

#endif