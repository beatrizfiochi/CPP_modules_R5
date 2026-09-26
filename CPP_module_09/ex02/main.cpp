/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:45:00 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:45:01 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>

#include "PmergeMe.hpp"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <positive integers>" << std::endl;
        return 1;
    }

    PmergeMe sorter;
    for (int i = 1; i < argc; ++i) {
        if (!sorter.push(argv[i])) {
            std::cerr << "Error" << std::endl;
            return 1;
        }
    }

    if (!sorter.run()) {
        return 1;
    }

    return 0;
}
