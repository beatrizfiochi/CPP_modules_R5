/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 09:59:46 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/12/11 22:49:27 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <iostream>
#include <exception>

int main (int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Please insert the expected argument." << std::endl;
        return 1;
    }

    try {
        RPN rpn;
        int result = rpn.calculate(argv[1]);
        std::cout << result << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
