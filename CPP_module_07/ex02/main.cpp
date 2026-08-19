/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 16:57:54 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/08/19 17:13:58 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Array.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

#define MAX_VAL 750

int main(void) {
    Array<int> numbers(MAX_VAL);
    int *mirror = new int[MAX_VAL];

    srand(time(NULL));
    for (int i = 0; i < MAX_VAL; i++) {
        const int value = rand();
        numbers[i] = value;
        mirror[i] = value;
    }

    //SCOPE
    {
        Array<int> tmp = numbers;
        Array<int> test(tmp);
    }

    std::cout << "--- subject main ---" << std::endl;
    for (int i = 0; i < MAX_VAL; i++) {
        if (mirror[i] != numbers[i]) {
            std::cerr << "didn't save the same value!!" << std::endl;
            delete [] mirror;
            return (1);
        }
    }
    std::cout << "every value survived the copies" << std::endl;

    try {
        numbers[-2] = 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
    try {
        numbers[MAX_VAL] = 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    for (int i = 0; i < MAX_VAL; i++)
        numbers[i] = rand();
    delete [] mirror;

    Array<int> empty;

    std::cout << "--- empty array ---" << std::endl;
    std::cout << "size: " << empty.size() << std::endl;

    Array<int> values(5);

    std::cout << "--- default values ---" << std::endl;
    for (unsigned int i = 0; i < values.size(); i++)
        std::cout << "values[" << i << "] = " << values[i] << std::endl;

    for (unsigned int i = 0; i < values.size(); i++)
        values[i] = i * 10;

    Array<int> copy(values);
    Array<int> assigned;
    assigned = values;

    values[0] = 42;

    std::cout << "--- copy and assignment are independent ---" << std::endl;
    std::cout << "values[0] = " << values[0] << std::endl;
    std::cout << "copy[0] = " << copy[0] << std::endl;
    std::cout << "assigned[0] = " << assigned[0] << std::endl;

    Array<std::string> words(2);
    words[0] = "hello";
    words[1] = "template";

    std::cout << "--- string array ---" << std::endl;
    for (unsigned int i = 0; i < words.size(); i++)
        std::cout << "words[" << i << "] = " << words[i] << std::endl;

    std::cout << "--- out of bounds ---" << std::endl;
    try {
        values[values.size()] = 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
    try {
        values[-1] = 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
    return (0);
}
