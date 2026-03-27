/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PresidentialPardonForm.cpp                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:46:08 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/27 10:48:15 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <iostream>
#include <string>

/* --------------------Constructors-------------------- */

PresidentialPardonForm::PresidentialPardonForm(void)
    : AForm("Presidential Pardon Form", 25, 5), _target("Not set target") {}

PresidentialPardonForm::PresidentialPardonForm(std::string newTarget)
    : AForm("Presidential Pardon Form", 25, 5), _target(newTarget) {}

PresidentialPardonForm::PresidentialPardonForm(const PresidentialPardonForm &other)
    : AForm(other), _target(other._target) {}

/* --------------------Operators-------------------- */

PresidentialPardonForm& PresidentialPardonForm::operator=(const PresidentialPardonForm &other)
{
    if (this != &other)
    {
        AForm::operator=(other);
        this->_target = other._target;
    }
    return (*this);
}

/* --------------------Destructor-------------------- */

PresidentialPardonForm::~PresidentialPardonForm(void) {}

/* --------------------Member Functions-------------------- */

void PresidentialPardonForm::executeAction(void) const
{
    std::cout << this->_target << " has been pardoned by Zaphod Beeblebrox" << std::endl;
}
