#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <iterator>
#include <utility>
#include <vector>

class Algorithms
{
public:
    template <typename It, typename Pred>
    static It findIf(It first, It last, Pred pred);

    template <typename It, typename Pred>
    static int countIf(It first, It last, Pred pred);

    template <typename It, typename Func>
    static void forEach(It first, It last, Func fn);

    template <typename It, typename Compare>
    static void sort(It first, It last, Compare comp);

    template <typename It, typename Pred>
    static auto collectPointersIf(It first, It last, Pred pred)
        -> std::vector<typename std::iterator_traits<It>::pointer>;
};

#endif
