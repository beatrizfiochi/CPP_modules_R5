/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:43:01 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:43:03 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <sstream>
#include <string>

#include "RPN.hpp"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " \"<expression>\"" << std::endl;
        return 1;
    }

    RPN rpn;

    // std::istringstream splits on any run of whitespace, so extra spaces and
    //   tabs between tokens are handled for free. push() owns what a token may
    //   be, so main only has to split them out.
    std::istringstream expression(argv[1]);
    std::string token;
    while (expression >> token) {
        if (!rpn.push(token)) {
            std::cerr << "Error" << std::endl;
            return 1;
        }
    }

    int result;
    if (!rpn.getResult(result)) {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    std::cout << result << std::endl;

    return 0;
}
