/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:50:40 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/29 14:52:16 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "Intern.hpp"
#include <iostream>
#include <string>
#include <ctime>
#include <bits/stdc++.h>

int	main(void)
{
	srand(time(NULL));

	Bureaucrat a("Arnald", 1);
	Intern noOne;
	AForm* form1;
	AForm* form2;
	AForm* form3;
	AForm* form4;

	std::cout << " ----- Intern Makes Forms ----- " << std::endl;
	try {
		form1 = noOne.makeForm("blablabla", "target");
	} catch (std::exception& error) {
		std::cout << error.what() << std::endl;
		form1 = NULL;
	}
	std::cout << std::endl;

	try {
		form2 = noOne.makeForm("shrubbery creation", "shrub");
		a.signForm(*form2);
		a.executeForm(*form2);
	} catch (std::exception& error) {
		std::cout << error.what() << std::endl;
		form2 = NULL;
	}
	std::cout << std::endl;

	try {
		form3 = noOne.makeForm("robotomy request", "robot");
		a.signForm(*form3);
		a.executeForm(*form3);
	} catch (std::exception& error) {
		std::cout << error.what() << std::endl;
		form3 = NULL;
	}
	std::cout << std::endl;

	try {
		form4 = noOne.makeForm("presidential pardon", "pardon");
		a.signForm(*form4);
		a.executeForm(*form4);
	} catch (std::exception& error) {
		std::cout << error.what() << std::endl;
		form4 = NULL;
	}

    if (form1) delete form1;
	if (form2) delete form2;
	if (form3) delete form3;
	if (form4) delete form4;
    
	return (0);
}
