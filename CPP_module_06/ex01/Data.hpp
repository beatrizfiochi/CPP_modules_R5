/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 15:59:29 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/07/12 17:02:25 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DATA_H
# define DATA_H

# include <iostream>
# include <string>

class Data {
    public:
        Data(std::string firstName, std::string lastName, std::string email, int age);
        ~Data(void);

        void print() const;
    private:
        std::string _firstName;
        std::string _lastName;
        std::string _email;
        int _age;
    
        Data(void);
        Data(const Data &other);
        Data& operator = (const Data &other);
};

#endif