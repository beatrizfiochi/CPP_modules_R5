/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:46:48 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:46:49 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstddef>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <sys/time.h>

#include "PmergeMe.hpp"

// Elapsed wall-clock time in microseconds
static double nowMicros() {
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return (static_cast<double>(tv.tv_sec) * 1000000.0)
        + static_cast<double>(tv.tv_usec);
}

// Digits only, so "-1" (the subject's own error example), "+1", " 1" and "1.5"
//   are all rejected before the stream sees them; the stream then rejects
//   anything past INT_MAX by setting failbit.
static bool toInt(const std::string &token, int &out) {
    if (token.empty()
        || (token.find_first_not_of("0123456789") != std::string::npos)) {
        return false;
    }

    std::istringstream iss(token);
    iss >> out;
    return !iss.fail();
}

static void printSequence(const std::string &label, const std::vector<int> &seq) {
    std::cout << label;
    for (size_t i = 0; i < seq.size(); ++i) {
        std::cout << " " << seq[i];
    }
    std::cout << std::endl;
}

// The two containers run the same algorithm over the same input, so they must
//   end up with the same sequence. They hold different types, so == is not
//   available and the elements are walked pairwise.
static bool sameResult(const std::vector<int> &vec, const std::deque<int> &deq) {
    if (vec.size() != deq.size()) {
        return false;
    }
    for (size_t i = 0; i < vec.size(); ++i) {
        if (vec[i] != deq[i]) {
            return false;
        }
    }
    return true;
}

PmergeMe::PmergeMe() : vecMicros(0), deqMicros(0) {}

PmergeMe::~PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other)
    : input(other.input), vecSorted(other.vecSorted), deqSorted(other.deqSorted),
      vecMicros(other.vecMicros), deqMicros(other.deqMicros) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
    if (this != &other) {
        this->input = other.input;
        this->vecSorted = other.vecSorted;
        this->deqSorted = other.deqSorted;
        this->vecMicros = other.vecMicros;
        this->deqMicros = other.deqMicros;
    }
    return *this;
}

bool PmergeMe::push(const std::string &token) {
    int value;

    if (!toInt(token, value)) {
        return false;
    }
    this->input.push_back(value);
    return true;
}

bool PmergeMe::run() {
    // Each measurement covers filling the container as well as sorting it, so
    //   the data management counts towards the reported time. `input` is left
    //   untouched to print the sequence as it was given.
    double start = nowMicros();
    this->vecSorted.assign(this->input.begin(), this->input.end());
    this->sortVector();
    this->vecMicros = nowMicros() - start;

    start = nowMicros();
    this->deqSorted.assign(this->input.begin(), this->input.end());
    this->sortDeque();
    this->deqMicros = nowMicros() - start;

    // Checked outside both timed sections so it costs neither container.
    if (!sameResult(this->vecSorted, this->deqSorted)) {
        std::cerr << "Error: the two containers produced different results"
                  << std::endl;
        return false;
    }

    printSequence("Before:", this->input);
    printSequence("After: ", this->vecSorted);

    std::cout << std::fixed << std::setprecision(5);
    std::cout << "Time to process a range of " << this->input.size()
              << " elements with std::vector : " << this->vecMicros << " us"
              << std::endl;
    std::cout << "Time to process a range of " << this->input.size()
              << " elements with std::deque  : " << this->deqMicros << " us"
              << std::endl;

    return true;
}
