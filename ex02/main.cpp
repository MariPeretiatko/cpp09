#include <iostream>
#include <cstdlib>
#include <ctime>

#include "PmergeMe.hpp"

#include "Colors.hpp"

// int main(int argc, char **argv)
// {
//   if (argc < 1)
//   {
//     std::cerr << "Error bad input" << std::endl;
//     return 1;
//   }
//   std::vector<int> vec;
//   int value;
//   for (int i = 1; i < argc; ++i)
//   {
//     std::string arg(argv[i]);
//     value = std::atoi(arg.c_str());
//     vec.push_back(value);
//   }
//   //  PmergeMe::show_vector(vec);
//   //  std::cout << std::endl;

//   // PmergeMe::pairs_sort(vec);

//   // //  PmergeMe::show_vector(vec);
//   // //  std::cout << std::endl;

//   // PmergeMe::max_pairs_insertions_sort(vec);
//   // PmergeMe::show_vector(vec);
//   // std::cout << std::endl;

//   // PmergeMe::pre_sort(vec);

//   // // PmergeMe::show_vector(vec);
//   // // std::cout << std::endl;

//   clock_t start = clock();

//   PmergeMe::sort_container(vec);

//   clock_t end = clock(); // конец времени

//   PmergeMe::show_vector(vec);
//   double duration = static_cast<double>(end - start) / CLOCKS_PER_SEC;
//   std::cout << "Время выполнения: " << duration << " секунд" << std::endl;

//   return 0;
// }

#include <iostream>
#include <vector>
#include <deque>
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <sys/time.h>

#include "PmergeMe.hpp"

static bool parse_positive_int(const char *s, int &out)
{
    if (s == NULL || *s == '\0') return false;
    // allow only digits
    const char *p = s;
    if (*p == '+') ++p; // allow optional +
    if (*p == '\0') return false;
    while (*p)
    {
        if (*p < '0' || *p > '9') return false;
        ++p;
    }
    errno = 0;
    long val = strtol(s, NULL, 10);
    if (errno != 0) return false;
    if (val <= 0 || val > INT_MAX) return false;
    out = (int)val;
    return true;
}

static long timeval_diff_us(const struct timeval &start, const struct timeval &end)
{
    long sec = end.tv_sec - start.tv_sec;
    long usec = end.tv_usec - start.tv_usec;
    return sec * 1000000L + usec;
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    std::vector<int> input;
    input.reserve(argc - 1);

    for (int i = 1; i < argc; ++i)
    {
        int v;
        if (!parse_positive_int(argv[i], v))
        {
            std::cerr << "Error" << std::endl;
            return 1;
        }
        input.push_back(v);
    }

    // Print Before
    std::cout << "Before: ";
    PmergeMe::printVector(input);

    // Prepare copies for vector and deque
    std::vector<int> vec = input;
    std::deque<int> deq;
    for (size_t i = 0; i < input.size(); ++i) deq.push_back(input[i]);

    // Time vector sorting
    struct timeval t_start, t_end;
    gettimeofday(&t_start, NULL);
    PmergeMe::sortVector(vec);
    gettimeofday(&t_end, NULL);
    long time_vec_us = timeval_diff_us(t_start, t_end);

    // Time deque sorting
    gettimeofday(&t_start, NULL);
    PmergeMe::sortDeque(deq);
    gettimeofday(&t_end, NULL);
    long time_deq_us = timeval_diff_us(t_start, t_end);

    // Print After (from vector result)
    std::cout << "After: ";
    PmergeMe::printVector(vec);

    // Print timings
    size_t n = input.size();
    std::cout.setf(std::ios::fixed);
    std::cout.precision(6);
    std::cout << "Time to process a range of " << n << " elements with std::vector : " << (double)time_vec_us << " us" << std::endl;
    std::cout << "Time to process a range of " << n << " elements with std::deque  : " << (double)time_deq_us << " us" << std::endl;

    return 0;
}