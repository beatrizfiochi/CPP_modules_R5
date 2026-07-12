/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 17:03:42 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/07/12 17:17:49 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"
#include "Data.hpp"
#include <iostream>

int main (void) {
    Data data("Beatriz", "Fiochi", "bfiochi-@gmail.com", 29);
    std::cout << "original:\n";
    data.print();

    Data *original = &data;
    uintptr_t raw = Serializer::serialize(original);
    Data* ptr = Serializer::deserialize(raw);

    std::cout << "\noriginal: " << original << "\n";
    std::cout << "raw: " << raw << "\n";
    std::cout << "ptr: " << ptr << "\n";

    if (ptr == original)
        std::cout << "\nSame pointer\n";
    else
        std::cout << "\nDifferent pointers\n";

    std::cout << "\nptr:\n";
    ptr->print();

    return 0;
}