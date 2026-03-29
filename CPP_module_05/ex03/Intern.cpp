/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29 14:09:53 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/29 15:19:34 by bfiochi-         ###   ########.fr       */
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

Intern::Intern(void) {}

Intern::Intern(const Intern &other)
{
    *this = other;
}

Intern& Intern::operator=(const Intern &other)
{
    if (this != &other)
        *this = other;
    return (*this);
}

Intern::~Intern(void) {}
        
static AForm* createShrubberyCreationForm(std::string const &target)
{
    return (new ShrubberyCreationForm(target));
}

static AForm* createRobotomyRequestForm(std::string const &target)
{
    return (new RobotomyRequestForm(target));
}

static AForm* createPresidentialPardonForm(std::string const &target)
{
    return (new PresidentialPardonForm(target));
}

AForm* Intern::makeForm(std::string formName, std::string target)
{
    std::string const name[3] =
        {"shrubbery creation", "robotomy request", "presidential pardon"};
    AForm* (*createForm[3])(std::string const&) = 
        {&createShrubberyCreationForm, &createRobotomyRequestForm, &createPresidentialPardonForm};

    for (int i = 0; i < 3; i++)
    {
        if (name[i] == formName)
        {
            std::cout << "Intern creates " << formName << " form." << std::endl;
            return (createForm[i](target));
        }
    }

    throw FormNameUnknown();
}

char const* Intern::FormNameUnknown::what() const throw()
{
    return ("Error: form name does not exist");
}