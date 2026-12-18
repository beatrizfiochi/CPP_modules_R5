/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:34:35 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/12/14 17:53:00 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

# include <vector>
# include <deque>
# include <string>

class PmergeMe {
    public:
        PmergeMe(void);
        PmergeMe(int argc, char **argv);
        PmergeMe(const PmergeMe &other);
        PmergeMe& operator = (const PmergeMe &other);
        ~PmergeMe(void);

        void sort(void);

    private:
        std::vector<int> original;      // validated input (the "Before" line)
        std::vector<int> vector_chain;  // result sorted with vector
        std::deque<int> deque_chain;    // result sorted with deque
        double micros_vec;
        double micros_deq;

        static int parse(const std::string &input);
        static void vec_sort(std::vector<int> &chain);
        static void deq_sort(std::deque<int> &chain);
        void print_result(void) const;

};

#endif
