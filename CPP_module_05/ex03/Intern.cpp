/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29 14:09:53 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/29 14:46:48 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Intern.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <iostream>
#include <string>
#include <exception>

/* --------------------Constructors-------------------- */

Intern::Intern(void) {}

Intern::Intern(const Intern &other)
{
    *this = other;
}

/* --------------------Operators-------------------- */

Intern& Intern::operator=(const Intern &other)
{
    if (this != &other)
        *this = other;
    return (*this);
}

/* --------------------Destructor-------------------- */

Intern::~Intern(void) {}

/* --------------------Member Functions-------------------- */

AForm* Intern::makeForm(std::string formName, std::string target)
{
    int formId = -1;
    std::string form[3] = {"shrubbery creation", "robotomy request", "presidential pardon"};
    
    for (int i = 0; i < 3; i++)
    {
        if (form[i] == formName)
        {
            formId = i;
            break ;
        }
    }
    if (formId != -1)
        std::cout << "Intern creates " << formName << std::endl;
    switch (formId)
    {
        case 0:
            return (new ShrubberyCreationForm(target));
        case 1:
            return (new RobotomyRequestForm(target));
        case 2:
            return (new PresidentialPardonForm(target));
        default:
            throw Intern::FormNameUnknown();
    }
}

/* --------------------Exception Classes-------------------- */

char const* Intern::FormNameUnknown::what() const throw()
{
    return ("Error: Form name does not exist");
}