/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 17:26:33 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/07/12 17:39:55 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

Base* generate(void) {
    // Generate a random number between 0 and 2
    int randomNum = rand() % 3;

    if (randomNum == 0) {
        return new A();
    } else if (randomNum == 1) {
        return new B();
    } else
        return new C();
}

//  dynamic_cast with pointers, 
//   if the cast fails, it returns a null pointer.
void identify(Base* p) {
    std::cout << "Identify by pointer: ";
    if (dynamic_cast<A *>(p))
        std::cout << "A\n";
    else if (dynamic_cast<B *>(p))
        std::cout << "B\n";
    else if (dynamic_cast<C *>(p))
        std::cout << "C\n";
    else
        std::cout << "Unknown\n";
}

//  dynamic_cast with references, if the cast fails, 
//   it throws a std::bad_cast exception.
void identify(Base& p) {
    std::cout << "Identify by reference: ";
    try {
        (void)dynamic_cast<A &>(p);
        std::cout << "A\n";
        return;
    } catch (std::exception &) {}

    try {
        (void)dynamic_cast<B &>(p);
        std::cout << "B\n";
        return;
    } catch (std::exception &) {}

    try {
        (void)dynamic_cast<C &>(p);
        std::cout << "C\n";
        return;
    } catch (std::exception &) {}

    std::cout << "Unknown\n";
}

int main(void) {
    // srand() seeds rand()'s internal PRNG state; without it rand() always
    // starts from the same default seed (1), so generate() would pick the
    // same "random" class on every run of the program.
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    Base* base = generate();
    identify(base);
    identify(*base);
    delete base;
    
    return 0;
}