/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMeDeque.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:45:53 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:45:54 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstddef>

#include "PmergeMe.hpp"

// ---------------------------------------------------------------------------
// Merge-insertion over std::deque
// ---------------------------------------------------------------------------

typedef std::deque<int> DGroup;
typedef std::deque<DGroup> DGroups;

// Binary-inserts `group` into chain[0, high) and returns the index it landed
//   at. This is the "using binary insertion" of Knuth's step (iii), pdf page
//   197. Step (iii) itself sets no limit on the search; `high` comes from the
//   paragraph that derives (11), which counts only "the main chain up to and
//   including a_tk".
static size_t deqInsert(DGroups &chain, const DGroup &group, size_t high) {
    size_t low = 0;

    while (low < high) {
        size_t mid = low + ((high - low) / 2);
        if (group.back() < chain[mid].back()) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    // Shift by swapping buffers instead of chain.insert(), which would copy
    //   every group it moves past: a C++98 deque has no move constructor. A
    //   deque grows at either end, so shift in from whichever side is closer.
    if (low < (chain.size() - low)) {
        chain.push_front(group);
        for (size_t i = 0; i < low; ++i) {
            chain[i].swap(chain[i + 1]);
        }
    } else {
        chain.push_back(group);
        for (size_t i = chain.size() - 1; i > low; --i) {
            chain[i].swap(chain[i - 1]);
        }
    }
    return low;
}

// Merge insertion, discovered by Lester Ford, Jr. and Selmer Johnson, as
//   described in Art of Computer Programming - Volume 3 (Sorting & Searching),
//   section 5.3.1, pdf pages 196-197.
//   Sorts `groups` by each group's back() value, leaving every group's contents
//   untouched. With one element per group that sorts the sequence itself.
static void deqFordJohnson(DGroups &groups) {
    if (groups.size() < 2) {
        return;
    }

    // Step (i): "If n is odd, leave one element out." The left-out group has no
    //   partner, so it is held back and joins the pending b's below.
    bool hasUnpaired = (groups.size() % 2 != 0);
    DGroup unpaired;
    if (hasUnpaired) {
        unpaired = groups.back();
        groups.pop_back();
    }

    // Step (i): "Make pairwise comparisons of |n/2| disjoint pairs of
    //   elements." Each pair becomes one group holding [smaller..., larger...],
    //   so its back() is the pair's maximum and the halves can be split apart
    //   again once the recursion has permuted them.
    DGroups merged;
    for (size_t i = 0; i < groups.size(); i += 2) {
        bool inOrder = (groups[i].back() < groups[i + 1].back());
        const DGroup &b = inOrder ? groups[i] : groups[i + 1];
        const DGroup &a = inOrder ? groups[i + 1] : groups[i];

        DGroup pair(b);
        pair.insert(pair.end(), a.begin(), a.end());
        merged.push_back(pair);
    }

    // Step (ii): "Sort the |n/2| larger numbers, found in step (i), by merge
    //   insertion."
    deqFordJohnson(merged);

    // Step (iii): split each pair back apart into the a's (larger halves, now
    //   sorted) and the b's (smaller halves, still to be inserted).
    size_t half = merged[0].size() / 2;
    DGroups pend;
    DGroups chain;
    for (size_t i = 0; i < merged.size(); ++i) {
        pend.push_back(DGroup(merged[i].begin(), merged[i].begin() + half));
    }

    // Step (iii): "call b1 and the a's the main chain". b1 needs no comparison
    //   because b1 <= a1 and a1 is the smallest a.
    chain.push_back(pend[0]);
    for (size_t i = 0; i < merged.size(); ++i) {
        chain.push_back(DGroup(merged[i].begin() + half, merged[i].end()));
    }

    // Step (iii) names the elements a1..a|n/2| and b1..b[n/2], so for an odd
    //   count the element left out by step (i) is b[n/2], the last b. It takes
    //   its turn in order (11) rather than being appended afterwards: Knuth
    //   sorts 21 elements as ten pairs plus b11, and inserts "b11 (not b7)"
    //   at the head of its group, while the main chain is still short enough
    //   to need only four comparisons.
    if (hasUnpaired) {
        pend.push_back(unpaired);
    }

    size_t pairs = merged.size();

    // This code below is described in the formula (13) in the
    // Art of Computer Programming - Volume 3 (Sorting & Searching) pdf page 197
    // The rest go in tk = (2^(k+1) + (-1)^k)/3
    //
    // t(k-1) + t(k) = 2^k
    //
    // t(k+1) = 2^(k+1) − t(k)              apply (12) at k+1
    //   = 2·2^k     − t(k)            since 2^(k+1) = 2·2^k
    //   = 2·( t(k-1) + t(k) ) − t(k)  ← substitute 2^k = t(k-1) + t(k)
    //   = 2·t(k-1) + 2·t(k) − t(k)
    //   = t(k) + 2·t(k-1)
    //
    // 1, 3, 5, 11, 21, 43, 85, 171, 341, 683, 1365, 2731, 5461, 10923, ...
    size_t count = pend.size();
    size_t previous = 1;
    size_t current = 3;
    while (previous < count) {
        size_t first = (current < count) ? current : count;
        // Order (11) counts down inside each group: "b3,b2; b5,b4; b11,b10,
        //   ... ,b6", and stops at t(k-1)+1. Groups past `count` are skipped,
        //   Knuth's "leaving out all bj for j > |n/2|".
        for (size_t i = first; i > previous; --i) {
            // b_i <= a_i, so b_i can only land below a_i. Deriving (11), Knuth
            //   counts "the main chain up to and including a_tk" as
            //   2t(k-1) + (t(k) - t(k-1) - 1) = t(k-1) + t(k) - 1 = 2^k - 1
            //   elements. The i cancels out, so one bound serves the whole
            //   group. The unpaired element has no a, so it searches the
            //   whole chain.
            size_t bound = chain.size();
            if (i <= pairs) {
                bound = (previous + current) - 1;
                if (bound > chain.size()) {
                    bound = chain.size();
                }
            }
            deqInsert(chain, pend[i - 1], bound);
        }
        size_t next = current + (2 * previous);
        previous = current;
        current = next;
    }
    groups.swap(chain);
}

void PmergeMe::sortDeque() {
    DGroups groups;

    for (size_t i = 0; i < this->deqSorted.size(); ++i) {
        groups.push_back(DGroup(1, this->deqSorted[i]));
    }
    deqFordJohnson(groups);

    this->deqSorted.clear();
    for (size_t i = 0; i < groups.size(); ++i) {
        this->deqSorted.push_back(groups[i][0]);
    }
}
