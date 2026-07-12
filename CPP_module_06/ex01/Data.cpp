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

Data::Data(void) : _firstName(""), _lastName(""), _email(""), _age(0) {}

Data::Data(std::string firstName, std::string lastName, std::string email, int age)
    : _firstName(firstName), _lastName(lastName), _email(email), _age(age) {}

Data::Data(const Data &other)
    : _firstName(other._firstName), _lastName(other._lastName),
      _email(other._email), _age(other._age) {}

Data& Data::operator = (const Data &other) {
    if (this != &other) {
        _firstName = other._firstName;
        _lastName = other._lastName;
        _email = other._email;
        _age = other._age;
    }
    return *this;
}

Data::~Data(void) {}

void Data::print() const {
    std::cout << "First name: " << this->_firstName << "\n";
    std::cout << "Last name: " << this->_lastName << "\n";
    std::cout << "Email: " << this->_email << "\n";
    std::cout << "Age: " << this->_age << "\n";
}