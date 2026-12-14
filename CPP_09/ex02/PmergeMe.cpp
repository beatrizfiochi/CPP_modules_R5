/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:34:41 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/12/14 17:59:26 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include <stdexcept>
#include <sstream>
#include <iostream>
#include <sys/time.h>

// gettimeofday (POSIX) gives seconds + microseconds -> combined into one value in microseconds
static double now_micros() {
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return (static_cast<double>(tv.tv_sec) * 1000000.0) + static_cast<double>(tv.tv_usec);
}

PmergeMe::PmergeMe(void) : original(), vector_chain(), deque_chain(), micros_vec(0), micros_deq(0) {}

// Takes main's argv: validates each argument with parse() and stores the numbers in 'original'
// No arguments or an invalid argument -> exception
PmergeMe::PmergeMe(int argc, char **argv) : vector_chain(), deque_chain(), micros_vec(0), micros_deq(0) {
    if (argc < 2)
        throw std::runtime_error("Error");

    for (int i = 1; i < argc; i++) {
        int num = parse(argv[i]);
        original.push_back(num);
    }
}

PmergeMe::PmergeMe(const PmergeMe &other) : original(other.original), vector_chain(other.vector_chain), deque_chain(other.deque_chain), micros_vec(other.micros_vec), micros_deq(other.micros_deq) {}

PmergeMe& PmergeMe::operator = (const PmergeMe &other) {
    if (this != &other) {
        original = other.original;
        vector_chain = other.vector_chain;
        deque_chain = other.deque_chain;
        micros_vec = other.micros_vec;
        micros_deq = other.micros_deq;
    }

    return *this;
}

PmergeMe::~PmergeMe(void) {}

// Sorts with each container and measures the time
// The time includes COPYING the data into the container + SORTING
void PmergeMe::sort(void) {
    double start_v = now_micros();
    vector_chain = original;
    vec_sort(vector_chain);
    micros_vec = now_micros() - start_v;

    double start_d = now_micros();
    // vector and deque are different types: no direct assignment, so copy through iterators
    std::deque<int> copy(original.begin(), original.end());
    deque_chain = copy;
    deq_sort(deque_chain);
    micros_deq = now_micros() - start_d;
    print_result();
}

// Converts one argument to int. Error if: not a number ("abc"), leftover characters ("5abc", "3 5"),
// does not fit in an int ("2147483648": >> fails by itself) or not positive ("0", "-1")
int PmergeMe::parse(const std::string &input) {
    std::istringstream stream(input);
    int number;

    if (!(stream >> number))
        throw std::runtime_error("Error");

    // Consumes the remaining whitespace
    stream >> std::ws;

    if (!stream.eof())
        throw std::runtime_error("Error");

    if (number <= 0)
        throw std::runtime_error("Error");

    return number;
}

// Binary search: returns the position where 'number' must be inserted, looking only in chain[0 .. high)
// mid = low + (high - low) / 2. Equal values go right (inserted after the equal ones)
static size_t search_insert_pos(const std::vector<int> &chain, int number, size_t high) {
    size_t low = 0;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        if (number < chain[mid])
            high = mid;
        else
            low = mid + 1;
    }
    return low;
}

// Same search, deque version (overload: same name, different parameter type)
static size_t search_insert_pos(const std::deque<int> &chain, int number, size_t high) {
    size_t low = 0;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        if (number < chain[mid])
            high = mid;
        else
            low = mid + 1;
    }
    return low;
}


// Insertion order of the 'b' elements (pend indexes, already 0-based):
//   b3 b2 | b5 b4 | b11 b10 ... b6 | b21 ... b12 | ...
// Jacobsthal numbers: 1, 3, 5, 11, 21... (next = current + 2 * previous)
// Each group starts at the current number and goes down to previous + 1 (the last group is cut at size)
// Why: each binary search then works on a range of 2^k - 1 elements -> no wasted comparison
// It depends only on the size, not on the container: one function shared by vector and deque
static std::vector<size_t> jacobsthal_order(size_t size) {
    std::vector<size_t> order;
    size_t prev = 1;
    size_t current = 3;

    while (prev < size) {
        size_t top;
        if (size < current)
            top = size;
        else
            top = current;
        for (size_t i = top; i > prev; i--)
            order.push_back(i - 1);
        size_t next = current + (2 * prev);
        prev = current;
        current = next;
    }
    return order;
}

// Ford-Johnson (merge-insertion) with std::vector. Sorts 'chain' in place
void PmergeMe::vec_sort(std::vector<int> &chain) {
    // Base case: 0 or 1 element is already sorted
    if (chain.size() <= 1)
        return;


    // Odd size: the last element is left out (remnant). Store IF it exists and WHICH it is
    int remnant = -1;
    bool has_remnant = false;
    if (chain.size() % 2 != 0) {
        remnant = chain.back();
        has_remnant = true;
    }

    // Build pairs and order each pair: first = smaller (b), second = larger (a)
    std::vector<std::pair<int, int> > pairs;
    for (size_t i = 0; i + 1 < chain.size(); i+=2) {
        if (chain[i] < chain [i + 1])
            pairs.push_back(std::make_pair(chain[i], chain[i + 1]));
        else
            pairs.push_back(std::make_pair(chain[i + 1], chain[i]));
    }

    // Recursion: sort only the larger elements (the 'a'). 'larger' becomes the main chain
    std::vector<int> larger;
    for (size_t i = 0; i < pairs.size(); i++)
        larger.push_back(pairs[i].second);
    vec_sort(larger);

    // Find again the 'b' of each 'a' (now sorted): pend[k] is the pair of larger[k]
    //    'used' marks pairs already taken -> with duplicates, each 'a' gets a different 'b'
    //    The remnant goes at the end of pend (it has no 'a')
    std::vector<bool> used(pairs.size(), false);
    std::vector<int> pend;
    for (size_t i = 0; i < larger.size(); i++) {
        for (size_t j = 0; j < pairs.size(); j++) {
            if (pairs[j].second == larger[i] && !used[j]) {
                used[j] = true;
                pend.push_back(pairs[j].first);
                break;
            }
        }
    }
    if (has_remnant)
        pend.push_back(remnant);

    // pos[k] = where a_k is NOW in the main chain (it changes after each insertion)
    std::vector<size_t> pos;
    for (size_t i = 0; i < larger.size(); i++)
        pos.push_back(i);

    // b1 goes to the front with no comparison: b1 <= a1 (they are a pair) and a1 is the smallest 'a'
    //    Every 'a' moves one position to the right
    larger.insert(larger.begin(), pend[0]);
    for (size_t i = 0; i < pos.size(); i++)
        pos[i] += 1;

    // Insert the other 'b' in Jacobsthal order (k = index in pend)
    //    Each b_k searches only BEFORE its a_k (b_k <= a_k) -> smaller range, fewer comparisons
    //    The remnant (last in pend) has no 'a' -> searches the whole chain
    size_t bound;
    std::vector<size_t> order = jacobsthal_order(pend.size());
    for (size_t i = 0; i < order.size(); i++) {
        size_t k = order[i];
        if (has_remnant && k == pend.size() - 1)
            bound = larger.size();
        else
            bound = pos[k];
        size_t p = search_insert_pos(larger, pend[k], bound);
        larger.insert(larger.begin() + p, pend[k]);
        // Every 'a' at position p or after moved one position to the right
        for (size_t j = 0; j < pos.size(); j++) {
            if (pos[j] >= p)
                pos[j] += 1;
        }
    }

    chain = larger;
}

// Same algorithm as vec_sort, step by step, but with std::deque
// The recursion calls deq_sort itself
void PmergeMe::deq_sort(std::deque<int> &chain) {
    if (chain.size() <= 1)
        return;


    int remnant = -1;
    bool has_remnant = false;
    if (chain.size() % 2 != 0) {
        remnant = chain.back();
        has_remnant = true;
    }

    std::deque<std::pair<int, int> > pairs;
    for (size_t i = 0; i + 1 < chain.size(); i+=2) {
        if (chain[i] < chain [i + 1])
            pairs.push_back(std::make_pair(chain[i], chain[i + 1]));
        else
            pairs.push_back(std::make_pair(chain[i + 1], chain[i]));
    }

    std::deque<int> larger;
    for (size_t i = 0; i < pairs.size(); i++)
        larger.push_back(pairs[i].second);

    deq_sort(larger);

    std::deque<bool> used(pairs.size(), false);
    std::deque<int> pend;

    for (size_t i = 0; i < larger.size(); i++) {
        for (size_t j = 0; j < pairs.size(); j++) {
            if (pairs[j].second == larger[i] && !used[j]) {
                used[j] = true;
                pend.push_back(pairs[j].first);
                break;
            }
        }
    }

    if (has_remnant)
        pend.push_back(remnant);

    std::deque<size_t> pos;
    for (size_t i = 0; i < larger.size(); i++)
        pos.push_back(i);

    larger.insert(larger.begin(), pend[0]);

    for (size_t i = 0; i < pos.size(); i++)
        pos[i] += 1;

    size_t bound;
    std::vector<size_t> order = jacobsthal_order(pend.size());
    for (size_t i = 0; i < order.size(); i++) {
        size_t k = order[i];
        if (has_remnant && k == pend.size() - 1)
            bound = larger.size();
        else
            bound = pos[k];
        size_t p = search_insert_pos(larger, pend[k], bound);
        larger.insert(larger.begin() + p, pend[k]);

        for (size_t j = 0; j < pos.size(); j++) {
            if (pos[j] >= p)
                pos[j] += 1;
        }
    }

    chain = larger;
}

static void print_numbers(const std::vector<int> &numbers) {
    for (size_t i = 0; i < numbers.size(); ++i)
        std::cout << numbers[i] << " ";

    std::cout << std::endl;
}

void PmergeMe::print_result(void) const {
    std::cout << "Before: ";
    print_numbers(original);
    std::cout << "After: ";
    print_numbers(vector_chain);
    std::cout << "Time to process a range of "<< original.size() << " elements with std::vector: " << micros_vec << " us" << std::endl;
    std::cout << "Time to process a range of "<< original.size() << " elements with std::deque: " << micros_deq << " us" << std::endl;
}

