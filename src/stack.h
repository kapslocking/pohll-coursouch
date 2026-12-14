#ifndef STACK_H
#define STACK_H

#include "exceptions.h"
#include <utility>

template <typename T>
class Stack
{
private:
    T* data;
    int topIndex;
    int capacity;

    void grow();

public:
    Stack() noexcept;
    Stack(const Stack& other);
    Stack& operator=(const Stack& other);
    Stack(Stack&& other) noexcept;
    Stack& operator=(Stack&& other) noexcept;
    ~Stack();

    void swap(Stack& other) noexcept;
    void push(const T& value);
    void push(T&& value);
    T pop();

    T& top();
    const T& top() const;

    int size() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
};

#endif
