//
// Created by mperetia on 25.05.25.
//

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>

class PmergeMe
{
public:
    // vector implementation
    static void sortVector(std::vector<int> &data);
    static void printVector(const std::vector<int> &data);

    // deque implementation
    static void sortDeque(std::deque<int> &data);
    static void printDeque(const std::deque<int> &data);

private:
    // helpers for vector
    static void pairsSortVector(std::vector<std::pair<int, int>> &pairs);
    static void insertMinsVector(std::vector<int> &sortedChain, const std::vector<int> &mins);
    static std::vector<int> jacobsthalSequence(size_t n);

    // helpers for deque
    static void pairsSortDeque(std::deque<std::pair<int, int>> &pairs);
    static void insertMinsDeque(std::deque<int> &sortedChain, const std::vector<int> &mins);

    // binary insertion utilities
    static std::vector<int>::iterator binaryInsertPos(std::vector<int> &container, int value);
    static std::deque<int>::iterator binaryInsertPos(std::deque<int> &container, int value);
};

#endif // PMERGEME_HPP
