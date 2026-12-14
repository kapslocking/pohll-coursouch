#ifndef MENU_H
#define MENU_H

#include "exceptions.h"
#include "input.h"
#include <cstddef>
#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <utility>

template <typename T>
struct MenuItem
{
    std::string title;
    std::function<void(T&)> action;

    MenuItem() = default;
    MenuItem(const std::string& title, std::function<void(T&)> action);
};

template <typename T>
class Menu
{
private:
    std::string title;
    std::string exitLabel;
    T* target;
    MenuItem<T>* items;
    int count;
    int capacity;

    void grow();
    void clearStorage() noexcept;
    void copyItemsFrom(const Menu& other);

public:
    Menu(const std::string& title, T& targetObj, const std::string& exitLabel = "Exit");
    ~Menu();

    Menu(const Menu& other);
    Menu& operator=(const Menu& other);
    Menu(Menu&& other) noexcept;
    Menu& operator=(Menu&& other) noexcept;

    Menu& addItem(const std::string& itemTitle, std::function<void(T&)> action);
    int size() const noexcept;
    const MenuItem<T>& operator[](int index) const;

    void display(std::ostream& out = std::cout) const;
    int readChoice(std::istream& in = std::cin, std::ostream& out = std::cout) const;
    bool runOnce(std::istream& in = std::cin, std::ostream& out = std::cout);
    void run(std::istream& in = std::cin, std::ostream& out = std::cout);
};

#endif
