/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 18:15:21 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/08/20 18:46:08 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Span.hpp"

Span::Span(void): N(0) {}

Span::Span(unsigned int nbr): N(nbr) {}

Span::Span(const Span& other): N(other.N) {
    for(size_t i = 0; other.storage.size(); i++)
        this->storage[i] = other.storage[i];
}

Span& Span::operator = (const Span& other) {
    if (this != &other) {
        this->N = other.N;
        for (size_t i = 0; other.storage.size(); i++)
            this->storage[i] = other.storage[i];
    }
    return (*this);
}

Span::~Span(void) {}

void Span::addNumber(int nbr) {
    if (storage.size() < N) {
        storage.push_back(nbr);
    } else
        throw std::runtime_error("Error: span is full, can't add this number");
}

int Span::shortestSpan(void) const {
    if (storage.size() > 1) {
        int distance = INT_MAX;
        std::vector<int> sorted = storage;
        std::sort(sorted.begin(), sorted.end());
        for (size_t i = 0; i < sorted.size() - 1; i++) {
            if (sorted[i + 1] - sorted[i] < distance)
                distance = sorted[i + 1] - sorted[i];
        }
        return distance;
    } else
        throw std::runtime_error("Error: not enough numbers to calculate shortest distance");
}

int Span::longestSpan(void) const {
    if (storage.size() > 1) {
        int min = *std::min_element(storage.begin(), storage.end());
        int max = *std::max_element(storage.begin(), storage.end());
        return (max - min);
    } else
        throw std::runtime_error("Error: not enough numbers to calculate longest distance");
}
