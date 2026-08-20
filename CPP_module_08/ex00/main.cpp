/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 12:07:18 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/08/20 18:29:27 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "easyfind.hpp"
#include <vector>
#include <list>
#include <iostream>

int main (void) {
	std::cout << "-------Testing with Vector-------" << std::endl;
	std::vector<int> nbrs;
	for (int i = 0; i < 10; i++)
		nbrs.push_back(i);

	std::cout << "\nCreating vector: " << std::endl;
	for (size_t i = 0; i < nbrs.size(); i++)
		std::cout << nbrs.at(i) << " ";
	std::cout << std::endl;

	std::cout << "\nFind value: 6" << std::endl;
	try {
		::easyfind(nbrs, 6);
	} catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}

	std::cout << "\nFind value: 20" << std::endl;
	try {
		::easyfind(nbrs, 20);
	} catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}

	std::cout << "-------Testing with List-------" << std::endl;
	std::list<int> myList;
	for (int i = 42; i < 50; i++ )
	{
		if (i % 2)
			myList.push_front(i);
		else
			myList.push_back(i);
	}

	std::cout << "\nCreating list: " << std::endl;
	for (std::list<int>::iterator it = myList.begin(); it != myList.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;

	std::cout << "\nFind value: 42" << std::endl;
	try {
		::easyfind(myList, 42);
	} catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}

	std::cout << "\nFind value: 1" << std::endl;
	try {
		::easyfind(myList, 1);
	} catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}

	std::cout << "-------Testing with const Vector-------" << std::endl;
	const std::vector<int> constNbrs = nbrs;

	std::cout << "\nCreating vector: " << std::endl;
	for (size_t i = 0; i < constNbrs.size(); i++)
		std::cout << constNbrs.at(i) << " ";
	std::cout << std::endl;

	std::cout << "\nFind value: 9" << std::endl;
	try {
		::easyfind(constNbrs, 9);
	} catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}

	std::cout << "\nFind value: 10" << std::endl;
	try {
		::easyfind(constNbrs, 10);
	} catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}

	return 0;
}
