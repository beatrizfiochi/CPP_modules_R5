/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 18:15:15 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/08/20 18:30:40 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Span.hpp"

int main(void)
{
	std::cout << "------Subject Test------" << std::endl;
	Span sp = Span(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;

	std::cout << "\n------My Test------" << std::endl;
	std::cout << "\nSpan with 1 element: " << std::endl;
	{
		Span mySp(1);
		mySp.addNumber(17);
		try {
			std::cout << mySp.shortestSpan() << std::endl;
		} catch (std::exception& e) {
			std::cout << e.what() << std::endl;
		}
		try {
			std::cout << mySp.longestSpan() << std::endl;
		} catch (std::exception& e) {
			std::cout << e.what() << std::endl;
		}
	}

	std::cout << "\nEmpty Span: " << std::endl;
	{
		Span mySp(3);
		try {
			std::cout << mySp.shortestSpan() << std::endl;
			std::cout << mySp.longestSpan() << std::endl;
		} catch (std::exception& e) {
			std::cout << e.what() << std::endl;
		}
	}

	std::cout << "\nAdding too many nbrs:  " << std::endl;
	{
		Span mySp(3);
		try {
			mySp.addNumber(42);
			mySp.addNumber(6);
			mySp.addNumber(11);
			mySp.addNumber(2);
		} catch (std::exception& e) {
			std::cout << e.what() << std::endl;
		}
	}

	std::cout << "\nTesting with 11,000 numbers:  " << std::endl;
	Span mySp(11000);
	std::vector<int> vec;

	for (size_t i = 0; i < 11000; i++)
		vec.push_back(i);

	mySp.addNumber(vec.begin(), vec.end());
	std::cout << mySp.shortestSpan() << std::endl;
	std::cout << mySp.longestSpan() << std::endl;

	std::cout << "\nTrying to add on more number: " << std::endl;
	try {
		mySp.addNumber(222222);
	} catch (std::exception& e) {
			std::cout << e.what() << std::endl;
	}
	return 0;
}
