/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:50:40 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/27 11:07:46 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <ctime>
#include <bits/stdc++.h>

int	main(void)
{
    srand(std::time(NULL)); //randomize robotomy at runtime

    Bureaucrat amanda("Amanda", 25);
    ShrubberyCreationForm formA("Form A");
    std::cout << "\n-----------------Shrubbery Creation Form-----------------"<< std::endl;
    try
    {
        std::cout << amanda;
        std::cout << formA;
        amanda.signForm(formA);
        std::cout << formA;
        amanda.executeForm(formA);
    }
    catch(const std::exception& error)
    {
        std::cout << "Exception Shrubbery Creation Form: " << error.what() << std::endl;
    }

    Bureaucrat	barb("Barb", 5);
    std::cout << "\n-----------------Robotomy Request Form-----------------"<< std::endl;
    try
    {
        AForm *formPtr = new RobotomyRequestForm("Carol");
        std::cout << *formPtr;
        barb.signForm(*formPtr);
        std::cout << *formPtr;
        formPtr->execute(barb);

        delete formPtr;
    }
    catch (std::exception const& error)
    {
        std::cout << "Exception caught in main: " << error.what() << std::endl;
    }

    std::cout << "\n--Another Robotomy Request Form--"<< std::endl;
    RobotomyRequestForm	robotomy("Dani");
    try
    {
        std::cout << robotomy;
        barb.signForm(robotomy);
        std::cout << robotomy;
        robotomy.execute(barb);
    }
    catch (std::exception const& error)
    {
        std::cout << "Exception caught in main: " << error.what() << std::endl;
    }

    PresidentialPardonForm pardon("Elisa");
	std::cout << "\n-----------------Presidential Pardon Form-----------------"<< std::endl;
	try
	{
		std::cout << pardon;
		amanda.executeForm(pardon);
		amanda.signForm(pardon);
		std::cout << pardon;
		amanda.executeForm(pardon);
	}
	catch (std::exception const& error)
	{
		std::cout << "Exception Amanda error: " << error.what() << std::endl;
	}

    try
	{
		std::cout << barb;
		barb.signForm(pardon);
		std::cout << pardon;
		barb.executeForm(pardon);
	}
	catch (std::exception const& error)
	{
		std::cout << "Exception Barb error: " << error.what() << std::endl;
	}

	return (0);
}
