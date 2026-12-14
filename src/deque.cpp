#ifndef DEQUE_CPP
#define DEQUE_CPP

#include "deque.h"
#include "iterator.cpp"

template <typename T>
DequeNode<T>* Deque<T>::nodeAt(int index) const
{
    if (index < 0 || index >= count)
    {
        throw ContainerException(203, index, "Deque index out of range");
    }
    if (index <= count / 2)
    {
        DequeNode<T>* cur = head;
        for (int i = 0; i < index; ++i)
        {
            cur = cur->next;
        }
        return cur;
    }
    DequeNode<T>* cur = tail;
    for (int i = count - 1; i > index; --i)
    {
        cur = cur->prev;
    }
    return cur;
}

template <typename T>
void Deque<T>::unlinkNode(DequeNode<T>* node) noexcept
{
    if (node->prev != nullptr)
    {
        node->prev->next = node->next;
    }
    else
    {
        head = node->next;
    }
    if (node->next != nullptr)
    {
        node->next->prev = node->prev;
    }
    else
    {
        tail = node->prev;
    }
    delete node;
    --count;
}

template <typename T>
Deque<T>::Deque() noexcept
    : head(nullptr),
      tail(nullptr),
      count(0)
{
}

template <typename T>
Deque<T>::Deque(const Deque& other)
    : head(nullptr),
      tail(nullptr),
      count(0)
{
    for (const DequeNode<T>* cur = other.head; cur != nullptr; cur = cur->next)
    {
        pushBack(cur->data);
    }
}

template <typename T>
Deque<T>& Deque<T>::operator=(const Deque& other)
{
    if (this == &other)
    {
        return *this;
    }
    Deque copy(other);
    swap(copy);
    return *this;
}

template <typename T>
Deque<T>::Deque(Deque&& other) noexcept
    : head(other.head),
      tail(other.tail),
      count(other.count)
{
    other.head = nullptr;
    other.tail = nullptr;
    other.count = 0;
}

template <typename T>
Deque<T>& Deque<T>::operator=(Deque&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    clear();
    head = other.head;
    tail = other.tail;
    count = other.count;
    other.head = nullptr;
    other.tail = nullptr;
    other.count = 0;
    return *this;
}

template <typename T>
Deque<T>::~Deque()
{
    clear();
}

template <typename T>
void Deque<T>::swap(Deque& other) noexcept
{
    std::swap(head, other.head);
    std::swap(tail, other.tail);
    std::swap(count, other.count);
}

template <typename T>
void Deque<T>::clear() noexcept
{
    DequeNode<T>* cur = head;
    while (cur != nullptr)
    {
        DequeNode<T>* next = cur->next;
        delete cur;
        cur = next;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
void Deque<T>::pushBack(const T& value)
{
    DequeNode<T>* node = new DequeNode<T>(value);
    node->prev = tail;
    if (tail != nullptr)
    {
        tail->next = node;
    }
    else
    {
        head = node;
    }
    tail = node;
    ++count;
}

template <typename T>
void Deque<T>::pushFront(const T& value)
{
    DequeNode<T>* node = new DequeNode<T>(value);
    node->next = head;
    if (head != nullptr)
    {
        head->prev = node;
    }
    else
    {
        tail = node;
    }
    head = node;
    ++count;
}

template <typename T>
void Deque<T>::popBack()
{
    if (tail == nullptr)
    {
        throw ContainerException(204, -1, "Cannot pop element: deque is empty");
    }
    unlinkNode(tail);
}

template <typename T>
void Deque<T>::popFront()
{
    if (head == nullptr)
    {
        throw ContainerException(204, -1, "Cannot pop element: deque is empty");
    }
    unlinkNode(head);
}

template <typename T>
void Deque<T>::insertAt(int index, const T& value)
{
    if (index < 0 || index > count)
    {
        throw ContainerException(203, index, "Deque insert index out of range");
    }
    if (index == 0)
    {
        pushFront(value);
        return;
    }
    if (index == count)
    {
        pushBack(value);
        return;
    }
    DequeNode<T>* after = nodeAt(index);
    DequeNode<T>* before = after->prev;
    DequeNode<T>* node = new DequeNode<T>(value);
    node->prev = before;
    node->next = after;
    before->next = node;
    after->prev = node;
    ++count;
}

template <typename T>
void Deque<T>::eraseAt(int index)
{
    DequeNode<T>* target = nodeAt(index);
    unlinkNode(target);
}

template <typename T>
typename Deque<T>::Iterator Deque<T>::erase(Iterator pos)
{
    if (pos.owner != this || pos.current == nullptr)
    {
        throw ContainerException(205, -1, "Invalid iterator for deque erase");
    }
    DequeNode<T>* target = pos.current;
    Iterator nextIt(target->next, this);
    unlinkNode(target);
    return nextIt;
}

template <typename T>
T& Deque<T>::front()
{
    if (head == nullptr)
    {
        throw ContainerException(204, 0, "Deque is empty: cannot access front element");
    }
    return head->data;
}

template <typename T>
const T& Deque<T>::front() const
{
    if (head == nullptr)
    {
        throw ContainerException(204, 0, "Deque is empty: cannot access front element");
    }
    return head->data;
}

template <typename T>
T& Deque<T>::back()
{
    if (tail == nullptr)
    {
        throw ContainerException(204, -1, "Deque is empty: cannot access back element");
    }
    return tail->data;
}

template <typename T>
const T& Deque<T>::back() const
{
    if (tail == nullptr)
    {
        throw ContainerException(204, -1, "Deque is empty: cannot access back element");
    }
    return tail->data;
}

template <typename T>
T& Deque<T>::operator[](int index)
{
    return nodeAt(index)->data;
}

template <typename T>
const T& Deque<T>::operator[](int index) const
{
    return nodeAt(index)->data;
}

template <typename T>
Deque<T>& Deque<T>::operator+=(const T& value)
{
    pushBack(value);
    return *this;
}

template <typename T>
bool Deque<T>::operator==(const Deque& other) const
{
    if (count != other.count)
    {
        return false;
    }
    const DequeNode<T>* a = head;
    const DequeNode<T>* b = other.head;
    while (a != nullptr && b != nullptr)
    {
        if (!(a->data == b->data))
        {
            return false;
        }
        a = a->next;
        b = b->next;
    }
    return true;
}

template <typename T>
bool Deque<T>::operator!=(const Deque& other) const
{
    return !(*this == other);
}

template <typename T>
int Deque<T>::size() const noexcept
{
    return count;
}

template <typename T>
bool Deque<T>::empty() const noexcept
{
    return count == 0;
}

template <typename T>
typename Deque<T>::Iterator Deque<T>::begin() noexcept
{
    return Iterator(head, this);
}

template <typename T>
typename Deque<T>::Iterator Deque<T>::end() noexcept
{
    return Iterator(nullptr, this);
}

template <typename T>
typename Deque<T>::ConstIterator Deque<T>::begin() const noexcept
{
    return ConstIterator(head, this);
}

template <typename T>
typename Deque<T>::ConstIterator Deque<T>::end() const noexcept
{
    return ConstIterator(nullptr, this);
}

template <typename T>
typename Deque<T>::ConstIterator Deque<T>::cbegin() const noexcept
{
    return ConstIterator(head, this);
}

template <typename T>
typename Deque<T>::ConstIterator Deque<T>::cend() const noexcept
{
    return ConstIterator(nullptr, this);
}

template <typename U>
std::ostream& operator<<(std::ostream& out, const Deque<U>& deq)
{
    for (typename Deque<U>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        out << *it << '\n';
    }
    return out;
}

#endif
