/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:46:09 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:46:24 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <deque>
#include <string>
#include <vector>

class PmergeMe {
    public:
        PmergeMe();
        ~PmergeMe();
        PmergeMe(const PmergeMe &other);
        PmergeMe &operator=(const PmergeMe &other);

        // Validates one argument and appends it to the input sequence. Returns
        //   false unless the token is a non-negative integer fitting in an int,
        //   so "-1", "+1", "1.5" and "2147483648" are all rejected.
        bool push(const std::string &token);

        // Sorts a copy of the input with each container, timing the fill and
        //   the sort together, then prints the two sequences and both times.
        //   Returns false if the two containers disagree on the result, which
        //   would mean one of the implementations is broken.
        bool run();

    private:
        std::vector<int> input;
        std::vector<int> vecSorted;
        std::deque<int> deqSorted;
        double vecMicros;
        double deqMicros;

        // Merge-insertion is written once per container rather than as one
        //   generic function, as the subject advises.
        void sortVector();
        void sortDeque();
};

#endif
