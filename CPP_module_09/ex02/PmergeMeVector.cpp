/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMeVector.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 22:45:25 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/26 22:45:27 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstddef>

#include "PmergeMe.hpp"

// ---------------------------------------------------------------------------
// Merge-insertion over std::vector
// ---------------------------------------------------------------------------

typedef std::vector<int> VGroup;
typedef std::vector<VGroup> VGroups;

// Binary-inserts `group` into chain[0, high) and returns the index it landed
//   at. This is the "using binary insertion" of Knuth's step (iii), pdf page
//   197. Step (iii) itself sets no limit on the search; `high` comes from the
//   paragraph that derives (11), which counts only "the main chain up to and
//   including a_tk".
static size_t vecInsert(VGroups &chain, const VGroup &group, size_t high) {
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
    //   every group it moves past: a C++98 vector has no move constructor.
    chain.push_back(group);
    for (size_t i = chain.size() - 1; i > low; --i) {
        chain[i].swap(chain[i - 1]);
    }
    return low;
}

// Merge insertion, discovered by Lester Ford, Jr. and Selmer Johnson, as
//   described in Art of Computer Programming - Volume 3 (Sorting & Searching),
//   section 5.3.1, pdf pages 196-197.
//   Sorts `groups` by each group's back() value, leaving every group's contents
//   untouched. With one element per group that sorts the sequence itself.
static void vecFordJohnson(VGroups &groups) {
    if (groups.size() < 2) {
        return;
    }

    // Step (i): "If n is odd, leave one element out." The left-out group has no
    //   partner, so it is held back and joins the pending b's below.
    bool hasUnpaired = (groups.size() % 2 != 0);
    VGroup unpaired;
    if (hasUnpaired) {
        unpaired = groups.back();
        groups.pop_back();
    }

    // Step (i): "Make pairwise comparisons of |n/2| disjoint pairs of
    //   elements." Each pair becomes one group holding [smaller..., larger...],
    //   so its back() is the pair's maximum and the halves can be split apart
    //   again once the recursion has permuted them.
    VGroups merged;
    for (size_t i = 0; i < groups.size(); i += 2) {
        bool inOrder = (groups[i].back() < groups[i + 1].back());
        const VGroup &b = inOrder ? groups[i] : groups[i + 1];
        const VGroup &a = inOrder ? groups[i + 1] : groups[i];

        VGroup pair(b);
        pair.insert(pair.end(), a.begin(), a.end());
        merged.push_back(pair);
    }

    // Step (ii): "Sort the |n/2| larger numbers, found in step (i), by merge
    //   insertion."
    vecFordJohnson(merged);

    // Step (iii): split each pair back apart into the a's (larger halves, now
    //   sorted) and the b's (smaller halves, still to be inserted).
    size_t half = merged[0].size() / 2;
    VGroups pend;
    VGroups chain;
    pend.reserve(merged.size());
    // chain ends up holding every a and every b, unpaired included.
    chain.reserve((2 * merged.size()) + 1);
    for (size_t i = 0; i < merged.size(); ++i) {
        pend.push_back(VGroup(merged[i].begin(), merged[i].begin() + half));
    }

    // Step (iii): "call b1 and the a's the main chain". b1 needs no comparison
    //   because b1 <= a1 and a1 is the smallest a.
    chain.push_back(pend[0]);
    for (size_t i = 0; i < merged.size(); ++i) {
        chain.push_back(VGroup(merged[i].begin() + half, merged[i].end()));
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
            vecInsert(chain, pend[i - 1], bound);
        }
        size_t next = current + (2 * previous);
        previous = current;
        current = next;
    }
    groups.swap(chain);
}

void PmergeMe::sortVector() {
    VGroups groups;

    for (size_t i = 0; i < this->vecSorted.size(); ++i) {
        groups.push_back(VGroup(1, this->vecSorted[i]));
    }
    vecFordJohnson(groups);

    this->vecSorted.clear();
    for (size_t i = 0; i < groups.size(); ++i) {
        this->vecSorted.push_back(groups[i][0]);
    }
}
