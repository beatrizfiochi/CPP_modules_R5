/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RobotomyRequestForm.cpp                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 18:06:59 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/27 10:38:43 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AForm.hpp"
#include "RobotomyRequestForm.hpp"
#include <iostream>
#include <string>
#include <cstdlib>

/* --------------------Constructors-------------------- */

RobotomyRequestForm::RobotomyRequestForm(void)
    : AForm("Robotomy Request Form", 72, 45), _target("Not set target") {}

RobotomyRequestForm::RobotomyRequestForm(std::string newTarget)
    : AForm("Robotomy Request Form", 72, 45), _target(newTarget) {}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm &other)
    : AForm(other), _target(other._target) {}

/* --------------------Operators-------------------- */

RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm &other)
{
    if (this != &other)
    {
        AForm::operator=(other);
        this->_target = other._target;
    }
    return (*this);
}

/* --------------------Destructor-------------------- */

RobotomyRequestForm::~RobotomyRequestForm(void) {}

/* --------------------Member Functions-------------------- */

void RobotomyRequestForm::executeAction(void) const
{
    std::cout << "Drrrrrrrrrrrr Drrrrrrrrrrrr Drrrrrrrrrrrr" << std::endl;
    if (std::rand() % 2)
        std::cout << this->_target << " has been robotomized successfully" <<std::endl;
    else
        std::cout << this->_target << "'s robotomy failed" << std::endl;
}
