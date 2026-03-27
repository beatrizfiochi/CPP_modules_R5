/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ShrubberyCreationForm.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 17:47:44 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/20 18:05:06 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <iostream>
#include <string>
#include <fstream>

/* --------------------Constructors-------------------- */

ShrubberyCreationForm::ShrubberyCreationForm(void) 
    : AForm("Shrubbery Creation Form", 145, 137), _target("Not set target") {}

ShrubberyCreationForm::ShrubberyCreationForm(std::string newTarget)
    : AForm("Shrubbery Creation Form", 145, 137), _target(newTarget) {}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &other)
    : AForm(other), _target(other._target) {}

/* --------------------Operators-------------------- */

ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm &other)
{
    if (this != &other)
    {
        AForm::operator=(other);
        this->_target = other._target;
    }
    return (*this);
}

/* --------------------Destructor-------------------- */

ShrubberyCreationForm::~ShrubberyCreationForm(void) {}

/* --------------------Member Functions-------------------- */

void ShrubberyCreationForm::executeAction(void) const
{
    std::string filename = this->_target + "_shrubbery";
    std::ofstream outfile(filename.c_str());
    if (!outfile.is_open())
        throw std::logic_error("Error opening outfile");
    outfile <<
        "      _-_\n" <<
        "   /~~   ~~\\\n" <<
        " /~~         ~~\\\n" <<
        "{               }\n" <<
        " \\  _-     -_  /\n" <<
        "   ~  \\\\ //  ~\n" <<
        "_- -   | | _- _\n" <<
        "  _ -  | |   -_\n" <<
        "      // \\\\\n";
    outfile.close();
}
