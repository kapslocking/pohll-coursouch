#ifndef DEQUE_H
#define DEQUE_H

#include "exceptions.h"
#include "iterator.h"
#include <iostream>
#include <utility>

template <typename T>
class Deque
{
private:
    DequeNode<T>* head;
    DequeNode<T>* tail;
    int count;

    friend class DequeIterator<T>;
    friend class ConstDequeIterator<T>;

    DequeNode<T>* nodeAt(int index) const;
    void unlinkNode(DequeNode<T>* node) noexcept;

public:
    using Iterator = DequeIterator<T>;
    using ConstIterator = ConstDequeIterator<T>;

    Deque() noexcept;
    Deque(const Deque& other);
    Deque& operator=(const Deque& other);
    Deque(Deque&& other) noexcept;
    Deque& operator=(Deque&& other) noexcept;
    ~Deque();

    void swap(Deque& other) noexcept;
    void clear() noexcept;

    void pushBack(const T& value);
    void pushFront(const T& value);
    void popBack();
    void popFront();
    void insertAt(int index, const T& value);
    void eraseAt(int index);
    Iterator erase(Iterator pos);

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    T& operator[](int index);
    const T& operator[](int index) const;
    Deque& operator+=(const T& value);

    bool operator==(const Deque& other) const;
    bool operator!=(const Deque& other) const;

    int size() const noexcept;
    bool empty() const noexcept;

    Iterator begin() noexcept;
    Iterator end() noexcept;
    ConstIterator begin() const noexcept;
    ConstIterator end() const noexcept;
    ConstIterator cbegin() const noexcept;
    ConstIterator cend() const noexcept;

    template <typename U>
    friend std::ostream& operator<<(std::ostream& out, const Deque<U>& deq);
};

template <typename U>
std::ostream& operator<<(std::ostream& out, const Deque<U>& deq);

#endif
