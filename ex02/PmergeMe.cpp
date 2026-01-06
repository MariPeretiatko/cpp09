//
// Created by mperetia on 25.05.25.
//

#include "PmergeMe.hpp"
#include <algorithm>
#include <ctime>
#include <sys/time.h> // gettimeofday

// Vector implementation

std::vector<int> PmergeMe::jacobsthalSequence(size_t size)
{
    std::vector<int> jacob;
    jacob.push_back(0);
    jacob.push_back(1);

    int next = 1;
    for (int i = 2; next < size; i++)
    {
        next = jacob[i - 1] + (2 * jacob[i - 2]);
        jacob.push_back(next);
    }

    std::vector<int>::iterator it = jacob.begin();
    jacob.erase(++it);

    return jacob;
}

void PmergeMe::pairsSortVector(std::vector<std::pair<int, int>> &pairs)
{
    for (size_t i = 0; i < pairs.size(); ++i)
    {
        if (pairs[i].first > pairs[i].second)
            std::swap(pairs[i].first, pairs[i].second);
    }
}

std::vector<int>::iterator PmergeMe::binaryInsertPos(std::vector<int> &container, int value)
{
    size_t left = 0;
    size_t right = container.size();
    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (container[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }
    return container.begin() + left;
}

void PmergeMe::insertMinsVector(std::vector<int> &sortedChain, const std::vector<int> &mins)
{
    size_t mins_size = mins.size();
    if (mins_size == 0)
        return;

    std::vector<int> jacobsthal_sequence = jacobsthalSequence(mins_size);

    std::vector<char> inserted(mins_size, 0);

    // First insert indices from jacobsthal sequence, but ensure bounds
    for (size_t k = 0; k < jacobsthal_sequence.size(); ++k)
    {
        int idx = jacobsthal_sequence[k];
        if (idx < 0 || (size_t)idx >= mins_size)
            continue;
        if (inserted[idx])
            continue;
        std::vector<int>::iterator pos = binaryInsertPos(sortedChain, mins[idx]);
        sortedChain.insert(pos, mins[idx]);
        inserted[idx] = 1;
    }

    // Then insert remaining mins from last to first (classic approach)
    for (int i = (int)mins_size - 1; i >= 0; --i)
    {
        if (inserted[i])
            continue;
        std::vector<int>::iterator pos = binaryInsertPos(sortedChain, mins[i]);
        sortedChain.insert(pos, mins[i]);
        inserted[i] = 1;
    }
}

void PmergeMe::sortVector(std::vector<int> &data)
{
    size_t n = data.size();
    if (n <= 1)
        return;

    // 1) Build pairs
    std::vector<std::pair<int, int>> pairs;
    pairs.reserve((n + 1) / 2);

    size_t i = 0;
    while (i + 1 < n)
    {
        pairs.push_back(std::make_pair(data[i], data[i + 1]));
        i += 2;
    }
    bool hasLast = false;
    int lastVal = 0;
    if (i < n)
    {
        hasLast = true;
        lastVal = data[i];
    }

    pairsSortVector(pairs);

    std::vector<int> max;
    std::vector<int> mins;
    max.reserve(pairs.size() + (hasLast ? 1 : 0));
    mins.reserve(pairs.size());

    for (size_t k = 0; k < pairs.size(); ++k)
    {
        mins.push_back(pairs[k].first);
        max.push_back(pairs[k].second);
    }
    if (hasLast)
        max.push_back(lastVal);

    std::sort(max.begin(), max.end());

    // 5) Build sortedChain = max
    std::vector<int> sortedChain = max;

    // 6) Insert mins using Jacobsthal jacobsthal_sequence
    insertMinsVector(sortedChain, mins);

    // 7) Copy back to data
    data = sortedChain;
}

void PmergeMe::printVector(const std::vector<int> &data)
{
    for (size_t i = 0; i < data.size(); ++i)
    {
        if (i)
            std::cout << ' ';
        std::cout << data[i];
    }
    std::cout << std::endl;
}

// Deque implementation

void PmergeMe::pairsSortDeque(std::deque<std::pair<int, int>> &pairs)
{
    for (size_t i = 0; i < pairs.size(); ++i)
    {
        if (pairs[i].first > pairs[i].second)
            std::swap(pairs[i].first, pairs[i].second);
    }
}

std::deque<int>::iterator PmergeMe::binaryInsertPos(std::deque<int> &container, int value)
{
    size_t left = 0;
    size_t right = container.size();
    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (container[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }

    return container.begin() + left;
}

void PmergeMe::insertMinsDeque(std::deque<int> &sortedChain, const std::vector<int> &mins)
{
    size_t mins_size = mins.size();
    if (mins_size == 0)
        return;

    std::vector<int> jacobsthal_sequence = jacobsthalSequence(mins_size);
    std::vector<char> inserted(mins_size, 0);

    for (size_t k = 0; k < jacobsthal_sequence.size(); ++k)
    {
        int idx = jacobsthal_sequence[k];
        if (idx < 0 || (size_t)idx >= mins_size)
            continue;
        if (inserted[idx])
            continue;
        std::deque<int>::iterator pos = binaryInsertPos(sortedChain, mins[idx]);
        sortedChain.insert(pos, mins[idx]);
        inserted[idx] = 1;
    }

    for (int i = (int)mins_size - 1; i >= 0; --i)
    {
        if (inserted[i])
            continue;
        std::deque<int>::iterator pos = binaryInsertPos(sortedChain, mins[i]);
        sortedChain.insert(pos, mins[i]);
        inserted[i] = 1;
    }
}

void PmergeMe::sortDeque(std::deque<int> &data)
{
    size_t n = data.size();
    if (n <= 1)
        return;

    std::deque<std::pair<int, int>> pairs;
    pairs.resize((n + 1) / 2);

    size_t idx = 0;
    size_t i = 0;
    for (; i + 1 < n; i += 2)
    {
        pairs[idx++] = std::make_pair(data[i], data[i + 1]);
    }
    bool hasLast = false;
    int lastVal = 0;
    if (i < n)
    {
        hasLast = true;
        lastVal = data[i];
    }
    pairs.resize(idx);

    pairsSortDeque(pairs);

    std::vector<int> max;
    std::vector<int> mins;
    max.reserve(pairs.size() + (hasLast ? 1 : 0));
    mins.reserve(pairs.size());

    for (size_t k = 0; k < pairs.size(); ++k)
    {
        mins.push_back(pairs[k].first);
        max.push_back(pairs[k].second);
    }
    if (hasLast)
        max.push_back(lastVal);

    std::sort(max.begin(), max.end());

    std::deque<int> sortedChain;
    for (size_t k = 0; k < max.size(); ++k)
        sortedChain.push_back(max[k]);

    insertMinsDeque(sortedChain, mins);

    // copy back
    data.clear();
    for (size_t k = 0; k < sortedChain.size(); ++k)
        data.push_back(sortedChain[k]);
}

void PmergeMe::printDeque(const std::deque<int> &data)
{
    for (size_t i = 0; i < data.size(); ++i)
    {
        if (i)
            std::cout << ' ';
        std::cout << data[i];
    }
    std::cout << std::endl;
}
