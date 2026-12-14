#ifndef STACK_CPP
#define STACK_CPP

#include "stack.h"

template <typename T>
void Stack<T>::grow()
{
    int newCap = (capacity == 0) ? 8 : capacity * 2;
    T* next = new T[newCap];
    for (int i = 0; i < topIndex; ++i)
    {
        next[i] = static_cast<T&&>(data[i]);
    }
    delete[] data;
    data = next;
    capacity = newCap;
}

template <typename T>
Stack<T>::Stack() noexcept
    : data(nullptr),
      topIndex(0),
      capacity(0)
{
}

template <typename T>
Stack<T>::Stack(const Stack& other)
    : data(nullptr),
      topIndex(other.topIndex),
      capacity(other.capacity)
{
    if (capacity > 0)
    {
        data = new T[capacity];
        for (int i = 0; i < topIndex; ++i)
        {
            data[i] = other.data[i];
        }
    }
}

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack& other)
{
    if (this == &other)
    {
        return *this;
    }
    Stack copy(other);
    swap(copy);
    return *this;
}

template <typename T>
Stack<T>::Stack(Stack&& other) noexcept
    : data(other.data),
      topIndex(other.topIndex),
      capacity(other.capacity)
{
    other.data = nullptr;
    other.topIndex = 0;
    other.capacity = 0;
}

template <typename T>
Stack<T>& Stack<T>::operator=(Stack&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    delete[] data;
    data = other.data;
    topIndex = other.topIndex;
    capacity = other.capacity;
    other.data = nullptr;
    other.topIndex = 0;
    other.capacity = 0;
    return *this;
}

template <typename T>
Stack<T>::~Stack()
{
    clear();
}

template <typename T>
void Stack<T>::swap(Stack& other) noexcept
{
    std::swap(data, other.data);
    std::swap(topIndex, other.topIndex);
    std::swap(capacity, other.capacity);
}

template <typename T>
void Stack<T>::push(const T& value)
{
    if (topIndex == capacity)
    {
        grow();
    }
    data[topIndex++] = value;
}

template <typename T>
void Stack<T>::push(T&& value)
{
    if (topIndex == capacity)
    {
        grow();
    }
    data[topIndex++] = static_cast<T&&>(value);
}

template <typename T>
T Stack<T>::pop()
{
    if (topIndex == 0)
    {
        throw ContainerException(206, -1, "Cannot pop element: stack is empty");
    }
    T val = static_cast<T&&>(data[--topIndex]);
    return val;
}

template <typename T>
T& Stack<T>::top()
{
    if (topIndex == 0)
    {
        throw ContainerException(206, -1, "Stack is empty: no top element");
    }
    return data[topIndex - 1];
}

template <typename T>
const T& Stack<T>::top() const
{
    if (topIndex == 0)
    {
        throw ContainerException(206, -1, "Stack is empty: no top element");
    }
    return data[topIndex - 1];
}

template <typename T>
int Stack<T>::size() const noexcept
{
    return topIndex;
}

template <typename T>
bool Stack<T>::empty() const noexcept
{
    return topIndex == 0;
}

template <typename T>
void Stack<T>::clear() noexcept
{
    delete[] data;
    data = nullptr;
    topIndex = 0;
    capacity = 0;
}

#endif
