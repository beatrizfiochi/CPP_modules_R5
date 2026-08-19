/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 16:57:18 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/08/19 17:13:26 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_HPP
# define ARRAY_HPP

# include <iostream>
# include <exception>

template <typename T>
class Array {
    private:
        T *_array;
        unsigned int _size;
    public:
        Array(void): _array(NULL), _size(0) {}

        Array(unsigned int n) {
            if (n > 0) {
                _array = new T[n]();
                _size = n;
            } else {
                _array = NULL;
                _size = 0;
            }
        }

        Array(const Array& other): _size(other._size) {
            _array = new T[_size];
            for (unsigned int i = 0; i < _size; i++)
                _array[i] = other._array[i];
        }

        Array& operator = (const Array& other) {
            if (this != &other) {
                delete[] _array;
                _size = other._size;
                _array = new T[_size];
                for (unsigned int i = 0; i < _size; i++)
                    _array[i] = other._array[i];
            }
            return (*this);
        }

        ~Array(void) {
            if (_array)
                delete[] _array;
        }

        T& operator[](size_t index) {
            if (index >= _size)
                throw std::out_of_range("Index is out of range");
            return (_array[index]);
        }

        const T& operator[](size_t index) const {
            if (index >= _size)
                throw std::out_of_range("Index is out of range");
            return (_array[index]);
        }

        unsigned int size() const {
            return (this->_size);
        }
};

#endif
