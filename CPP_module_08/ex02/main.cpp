/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfiochi- <bfiochi-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/23 16:12:51 by bfiochi-          #+#    #+#             */
/*   Updated: 2026/09/20 11:28:39 by bfiochi-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "MutantStack.hpp"
#include <list>

void subjectTest(void);

int main(void) {
subjectTest();
	std::cout << "\n-----My Test-----" << std::endl;
 	std::cout << "\nCreate stack with 5 ints" << std::endl;
    MutantStack<int> mstack;
    std::cout << "mstack is: ";
    for (int i = 0; i < 5; i++){
        mstack.push((i + 1));
        std::cout << (i + 1) << " ";
    }    
    std::cout << std::endl;

	std::cout << "\nTest member functions of std::stack" << std::endl;
	std::cout << "top(): " << mstack.top() << std::endl; 
    std::cout << "empty(): " << mstack.empty() << std::endl;
    std::cout << "size(): " << mstack.size() << std::endl;
    std::cout << "pop(): ";
    mstack.pop();
    std::cout << "after pop(), top=" << mstack.top() << " and size=" << mstack.size() << std::endl;
    std::cout << "push(): ";
    mstack.push(50);
    std::cout << "after push(50) top=" << mstack.top() << std::endl;

	std::cout << "\nTest iterators" << std::endl;
	MutantStack<int>::iterator it = mstack.begin();
    MutantStack<int>::iterator ite = mstack.end();
    MutantStack<int>::reverse_iterator rit = mstack.rbegin();
    MutantStack<int>::reverse_iterator rite = mstack.rend();
    std::cout << "it: " << *it << std::endl;
	ite--;
    std::cout << "ite: " << *ite << std::endl;
    ite++;
    std::cout << "rit: " << *rit << std::endl;
    rite--;
    std::cout << "rite: " << *rite << std::endl;
    rite++;

	std::cout << "\nUsing iterators" << std::endl;
 	std::cout << "start to end: ";
    while (it != ite)
    {
        std::cout << *it << " ";
        ++it;
    }
    std::cout << std::endl;

    std::cout << "end to start: ";
    while (rit != rite)
    {
        std::cout << *rit << " ";
        ++rit;
    }
    std::cout << std::endl;

	std::cout << "\nTest const iterators" << std::endl;
	MutantStack<int>::const_iterator cit = mstack.begin();
    MutantStack<int>::const_iterator cite = mstack.end();
    std::cout << "cit: " << *cit << std::endl;
	cite--;
    std::cout << "cite: " << *cite << std::endl;
    cite++;
    
    std::cout << "start to end: ";
    while (cit != cite)
    {
        std::cout << *cit << " ";
        ++cit;
    }
    std::cout << std::endl;

	std::cout << "\nTest with std::list" << std::endl;
 	MutantStack<std::string> stack;
    stack.push("cat");
    stack.push("dog");
    stack.push("bird");
    
    std::list<std::string> lst;
    lst.push_back("cat");
    lst.push_back("dog");
    lst.push_back("bird");

    MutantStack<std::string>::iterator new_it = stack.begin();
    MutantStack<std::string>::iterator new_ite = stack.end();
    
    std::cout << "stack is: ";
    while(new_it != new_ite){
        std::cout << *new_it << " ";
        new_it++;
    }
    std::cout << std::endl;
    
	std::list<std::string>::iterator lit;
    std::cout << "list is: ";
    for(lit = lst.begin(); lit != lst.end(); lit++){
        std::cout << *lit << " ";
    }
    std::cout << std::endl;

    std::cout << std::endl;
    std::cout << "top of stack is: " << stack.top() << std::endl;
    std::cout << "top of list is: " << lst.back() << std::endl;
    
    std::cout << std::endl;
    stack.pop();
    lst.pop_back();
    std::cout << "after pop, top of stack is: " << stack.top() << std::endl;
    std::cout << "after pop_back, front of list is: " << lst.back() << std::endl;
	return 0;    
}

void subjectTest(void) {
	std::cout << "-----Subject Test-----" << std::endl;
	MutantStack<int> mstack;
	mstack.push(5);
	mstack.push(17);
	std::cout << "\nCheck first element: " << std::endl;
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << "\nCheck stack size after removing first element: " << std::endl;
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);
	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	std::cout << "\nFirst element: " << std::endl;
	std::cout << *it << std::endl;
	std::cout << "\nLast element: " << std::endl;
	std::cout << *ite  << std::endl;
	++it;
	--it;
	std::cout << "\nIterate whole stack: " << std::endl;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
}