/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AForm.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 17:14:51 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/20 17:25:07 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include <iostream>
#include <string>
#include <exception>

/* --------------------Constructors-------------------- */

AForm::AForm(void) : _name("Not set"), _isSigned(false), _signGrade(150), _executeGrade(150) {}

AForm::AForm(std::string name, int signGrade, int executeGrade)
    : _name(name), _isSigned(false), _signGrade(signGrade), _executeGrade(executeGrade)
{
    if (signGrade < 1 || executeGrade < 1)
        throw GradeTooHighException();
    if (signGrade > 150 || executeGrade > 150)
        throw GradeTooLowException();
}

AForm::AForm(const AForm& other) : _name(other._name), _isSigned(other._isSigned), _signGrade(other._signGrade), _executeGrade(other._executeGrade) {}

/* --------------------Operators-------------------- */

AForm& AForm::operator=(const AForm& other)
{
    if(this != &other)
    {
        if (this->_name != other._name || this->_signGrade != other._signGrade || this->_executeGrade != other._executeGrade)
            throw InvalidCopyAssignmentException();
        this->_isSigned = other._isSigned;
    }
    return (*this);
}

std::ostream &operator << (std::ostream &out, const AForm &form)
{
    out << "From " << form.getName() << " was created with: \n"
        << "Grade to sign: " << form.getSignGrade() << "\n"
        << "Grade to execute: " << form.getExecuteGrade() << "\n"
        << "This form is signed: " << (form.getIsSigned() ? "true" : "false") << "\n";
    return (out);
}

/* --------------------Destructor-------------------- */

AForm::~AForm(void) {}

/* --------------------Member Functions-------------------- */

const std::string AForm::getName(void) const
{
    return (this->_name);
}

bool AForm::getIsSigned(void) const
{
    return (this->_isSigned);
}

int AForm::getSignGrade(void) const
{
    return (this->_signGrade);
}

int AForm::getExecuteGrade(void) const
{
    return (this->_executeGrade);
}

void AForm::beSigned(const Bureaucrat &bureaucrat)
{
    if (this->_isSigned)
            throw FormAlreadySignException();
    if (bureaucrat.getGrade() <= this->_signGrade)
        this->_isSigned = true;
    else
        throw GradeTooLowException();
}

void AForm::execute(const Bureaucrat &executor) const
{
    if (!this->_isSigned)
        throw FormNotSignedException();
    if (this->_executeGrade < executor.getGrade())
        throw GradeTooLowException();
    std::cout << executor.getName() << " executed " << this->_name << "." << std::endl;
    this->executeAction();
}


/* --------------------Exception Classes-------------------- */

char const* AForm::GradeTooHighException :: what() const throw()
{
    return ("grade is too high");
}

char const* AForm::GradeTooLowException :: what() const throw()
{
    return ("grade is too low");
}

char const* AForm::InvalidCopyAssignmentException :: what() const throw()
{
    return ("invalid copy assignment");
}

char const* AForm::FormAlreadySignException :: what() const throw()
{
    return ("form is already signed");
}

char const* AForm::FormNotSignedException :: what() const throw()
{
    return ("form is not signed");
}