#ifndef ITERATOR_H
#define ITERATOR_H

#include "exceptions.h"
#include <cstddef>
#include <iterator>

template <typename T>
class Deque;

template <typename T>
class ConstDequeIterator;

template <typename T>
class DequeNode
{
private:
    T data;
    DequeNode<T>* prev;
    DequeNode<T>* next;

    template <typename U>
    friend class Deque;

    template <typename U>
    friend class DequeIterator;

    template <typename U>
    friend class ConstDequeIterator;

public:
    explicit DequeNode(const T& value);
    explicit DequeNode(T&& value);
};

template <typename T>
class DequeIterator
{
private:
    DequeNode<T>* current;
    const Deque<T>* owner;

    friend class Deque<T>;
    friend class ConstDequeIterator<T>;

public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    DequeIterator() noexcept;
    DequeIterator(DequeNode<T>* node, const Deque<T>* deq) noexcept;

    reference operator*() const;
    pointer operator->() const;

    DequeIterator& operator++();
    DequeIterator operator++(int);
    DequeIterator& operator--();
    DequeIterator operator--(int);

    bool operator==(const DequeIterator& other) const noexcept;
    bool operator!=(const DequeIterator& other) const noexcept;
};

template <typename T>
class ConstDequeIterator
{
private:
    const DequeNode<T>* current;
    const Deque<T>* owner;

    friend class Deque<T>;

public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = const T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    ConstDequeIterator() noexcept;
    ConstDequeIterator(const DequeNode<T>* node, const Deque<T>* deq) noexcept;
    ConstDequeIterator(const DequeIterator<T>& nonConst) noexcept;

    reference operator*() const;
    pointer operator->() const;

    ConstDequeIterator& operator++();
    ConstDequeIterator operator++(int);
    ConstDequeIterator& operator--();
    ConstDequeIterator operator--(int);

    bool operator==(const ConstDequeIterator& other) const noexcept;
    bool operator!=(const ConstDequeIterator& other) const noexcept;
};

#endif
