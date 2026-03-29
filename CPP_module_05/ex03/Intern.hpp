/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29 14:03:16 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/03/29 14:16:00 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERN_HPP
# define INTERN_HPP

# include <iostream>
# include <string>
# include <exception>
# include "AForm.hpp"

class AForm;

class Intern
{
    public:
        Intern(void);
        Intern(const Intern &other);
        Intern& operator=(const Intern &other);
        ~Intern(void);
        
        AForm* makeForm(std::string formName, std::string target);

        class FormNameUnknown : public std::exception
        {
            public:
                virtual char const* what() const throw();
        };
};

#endif