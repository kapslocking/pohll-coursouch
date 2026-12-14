#ifndef ITERATOR_CPP
#define ITERATOR_CPP

#include "iterator.h"

template <typename T>
DequeNode<T>::DequeNode(const T& value)
    : data(value),
      prev(nullptr),
      next(nullptr)
{
}

template <typename T>
DequeNode<T>::DequeNode(T&& value)
    : data(static_cast<T&&>(value)),
      prev(nullptr),
      next(nullptr)
{
}

template <typename T>
DequeIterator<T>::DequeIterator() noexcept
    : current(nullptr),
      owner(nullptr)
{
}

template <typename T>
DequeIterator<T>::DequeIterator(DequeNode<T>* node, const Deque<T>* deq) noexcept
    : current(node),
      owner(deq)
{
}

template <typename T>
typename DequeIterator<T>::reference DequeIterator<T>::operator*() const
{
    if (current == nullptr)
    {
        throw ContainerException(201, -1, "Attempt to dereference end iterator");
    }
    return current->data;
}

template <typename T>
typename DequeIterator<T>::pointer DequeIterator<T>::operator->() const
{
    if (current == nullptr)
    {
        throw ContainerException(201, -1, "Attempt to access member via end iterator");
    }
    return &(current->data);
}

template <typename T>
DequeIterator<T>& DequeIterator<T>::operator++()
{
    if (current == nullptr)
    {
        throw ContainerException(202, -1, "Iterator incremented past end()");
    }
    current = current->next;
    return *this;
}

template <typename T>
DequeIterator<T> DequeIterator<T>::operator++(int)
{
    DequeIterator copy = *this;
    ++(*this);
    return copy;
}

template <typename T>
DequeIterator<T>& DequeIterator<T>::operator--()
{
    if (current == nullptr)
    {
        if (owner == nullptr || owner->tail == nullptr)
        {
            throw ContainerException(202, -1, "Iterator decremented before begin()");
        }
        current = owner->tail;
        return *this;
    }
    if (current->prev == nullptr)
    {
        throw ContainerException(202, -1, "Iterator decremented before begin()");
    }
    current = current->prev;
    return *this;
}

template <typename T>
DequeIterator<T> DequeIterator<T>::operator--(int)
{
    DequeIterator copy = *this;
    --(*this);
    return copy;
}

template <typename T>
bool DequeIterator<T>::operator==(const DequeIterator& other) const noexcept
{
    return current == other.current && owner == other.owner;
}

template <typename T>
bool DequeIterator<T>::operator!=(const DequeIterator& other) const noexcept
{
    return !(*this == other);
}

template <typename T>
ConstDequeIterator<T>::ConstDequeIterator() noexcept
    : current(nullptr),
      owner(nullptr)
{
}

template <typename T>
ConstDequeIterator<T>::ConstDequeIterator(const DequeNode<T>* node, const Deque<T>* deq) noexcept
    : current(node),
      owner(deq)
{
}

template <typename T>
ConstDequeIterator<T>::ConstDequeIterator(const DequeIterator<T>& nonConst) noexcept
    : current(nonConst.current),
      owner(nonConst.owner)
{
}

template <typename T>
typename ConstDequeIterator<T>::reference ConstDequeIterator<T>::operator*() const
{
    if (current == nullptr)
    {
        throw ContainerException(201, -1, "Attempt to dereference end iterator");
    }
    return current->data;
}

template <typename T>
typename ConstDequeIterator<T>::pointer ConstDequeIterator<T>::operator->() const
{
    if (current == nullptr)
    {
        throw ContainerException(201, -1, "Attempt to access member via end iterator");
    }
    return &(current->data);
}

template <typename T>
ConstDequeIterator<T>& ConstDequeIterator<T>::operator++()
{
    if (current == nullptr)
    {
        throw ContainerException(202, -1, "Iterator incremented past end()");
    }
    current = current->next;
    return *this;
}

template <typename T>
ConstDequeIterator<T> ConstDequeIterator<T>::operator++(int)
{
    ConstDequeIterator copy = *this;
    ++(*this);
    return copy;
}

template <typename T>
ConstDequeIterator<T>& ConstDequeIterator<T>::operator--()
{
    if (current == nullptr)
    {
        if (owner == nullptr || owner->tail == nullptr)
        {
            throw ContainerException(202, -1, "Iterator decremented before begin()");
        }
        current = owner->tail;
        return *this;
    }
    if (current->prev == nullptr)
    {
        throw ContainerException(202, -1, "Iterator decremented before begin()");
    }
    current = current->prev;
    return *this;
}

template <typename T>
ConstDequeIterator<T> ConstDequeIterator<T>::operator--(int)
{
    ConstDequeIterator copy = *this;
    --(*this);
    return copy;
}

template <typename T>
bool ConstDequeIterator<T>::operator==(const ConstDequeIterator& other) const noexcept
{
    return current == other.current && owner == other.owner;
}

template <typename T>
bool ConstDequeIterator<T>::operator!=(const ConstDequeIterator& other) const noexcept
{
    return !(*this == other);
}

#endif
