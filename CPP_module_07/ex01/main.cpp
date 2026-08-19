/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 17:01:14 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/07/16 17:01:15 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "iter.hpp"
#include <iostream>
#include <string>

void addOne(int &n) {
    n += 1;
}

void shout(std::string const &s) {
    std::cout << s << " !" << std::endl;
}

int main( void ) {
    int numbers[5] = {1, 2, 3, 4, 5};
    std::size_t const numbersLen = sizeof(numbers) / sizeof(numbers[0]);

    std::cout << "--- int array before addOne ---" << std::endl;
    iter(numbers, numbersLen, myPrint<int>);

    iter(numbers, numbersLen, addOne);

    std::cout << "--- int array after addOne ---" << std::endl;
    iter(numbers, numbersLen, myPrint<int>);

    std::string words[3] = {"hello", "template", "world"};
    std::size_t const wordsLen = sizeof(words) / sizeof(words[0]);

    std::cout << "--- std::string array ---" << std::endl;
    iter(words, wordsLen, myPrint<std::string>);
    iter(words, wordsLen, shout);

    std::string const constWords[2] = {"i am", "const"};
    std::size_t const constWordsLen = sizeof(constWords) / sizeof(constWords[0]);

    std::cout << "--- const std::string array ---" << std::endl;
    iter(constWords, constWordsLen, myPrint<std::string>);
    iter(constWords, constWordsLen, shout);

    double const decimals[3] = {1.5, 2.25, 3.125};
    std::size_t const decimalsLen = sizeof(decimals) / sizeof(decimals[0]);

    std::cout << "--- const double array ---" << std::endl;
    iter(decimals, decimalsLen, myPrint<double>);

    return 0;
}
