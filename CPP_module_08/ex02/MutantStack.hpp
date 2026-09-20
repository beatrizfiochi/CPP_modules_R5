/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MutantStack.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/23 16:12:30 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/20 11:48:31 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MUTANTSTACK_HPP
# define MUTANTSTACK_HPP

# include <iostream>
# include <stack>
# include <deque>

template <typename T>
class MutantStack : public std::stack<T> {
    public:
        typedef typename std::stack<T>::container_type::iterator    iterator;
        typedef typename std::stack<T>::container_type::const_iterator  const_iterator;
        typedef typename std::stack<T>::container_type::reverse_iterator    reverse_iterator;
        typedef typename std::stack<T>::container_type::const_reverse_iterator  const_reverse_iterator;
        
        MutantStack(void) {}
        MutantStack(const MutantStack& other): std::stack<T>(other) {}
        MutantStack& operator = (const MutantStack& other) {
            std::stack<T>::operator=(other);
            return (*this);
        }
        ~MutantStack(void) {}

        iterator begin(void) {
            return (this->c.begin());
        }
        iterator end(void) {
            return (this->c.end());
        }

        const_iterator begin(void) const {
            return (this->c.begin());
        }
        const_iterator end(void) const {
            return (this->c.end());
        }   
        
        reverse_iterator rbegin(void) {
            return (this->c.rbegin());
        }
        reverse_iterator rend(void) {
            return (this->c.rend());
        }

        const_reverse_iterator rbegin(void) const {
            return (this->c.rbegin());
        }
        const_reverse_iterator rend(void) const {
            return (this->c.rend());
        }           
};

#endif
