#ifndef ALGORITHMS_CPP
#define ALGORITHMS_CPP

#include "algorithms.h"

template <typename It, typename Pred>
It Algorithms::findIf(It first, It last, Pred pred)
{
    for (; first != last; ++first)
    {
        if (pred(*first))
        {
            return first;
        }
    }
    return last;
}

template <typename It, typename Pred>
int Algorithms::countIf(It first, It last, Pred pred)
{
    int count = 0;
    for (; first != last; ++first)
    {
        if (pred(*first))
        {
            ++count;
        }
    }
    return count;
}

template <typename It, typename Func>
void Algorithms::forEach(It first, It last, Func fn)
{
    for (; first != last; ++first)
    {
        fn(*first);
    }
}

template <typename It, typename Compare>
void Algorithms::sort(It first, It last, Compare comp)
{
    for (It i = first; i != last; ++i)
    {
        It best = i;
        It j = i;
        ++j;
        for (; j != last; ++j)
        {
            if (comp(*j, *best))
            {
                best = j;
            }
        }
        if (best != i)
        {
            std::swap(*i, *best);
        }
    }
}

template <typename It, typename Pred>
auto Algorithms::collectPointersIf(It first, It last, Pred pred)
    -> std::vector<typename std::iterator_traits<It>::pointer>
{
    std::vector<typename std::iterator_traits<It>::pointer> result;
    for (; first != last; ++first)
    {
        if (pred(*first))
        {
            result.push_back(&(*first));
        }
    }
    return result;
}

#endif
