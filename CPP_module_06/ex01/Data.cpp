/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 16:05:32 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/07/12 17:03:35 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Data.hpp"

Data::Data(std::string firstName, std::string lastName, std::string email, int age) 
    : _firstName(firstName), _lastName(lastName), _email(email), _age(age) {}

Data::~Data(void) {}

void Data::print() const {
    std::cout << "First name: " << this->_firstName << "\n";
    std::cout << "Last name: " << this->_lastName << "\n";
    std::cout << "Email: " << this->_email << "\n";
    std::cout << "Age: " << this->_age << "\n";
}