#ifndef MENU_CPP
#define MENU_CPP

#include "menu.h"

template <typename T>
MenuItem<T>::MenuItem(const std::string& title, std::function<void(T&)> action)
    : title(title),
      action(std::move(action))
{
}

template <typename T>
void Menu<T>::grow()
{
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    MenuItem<T>* next = new MenuItem<T>[newCapacity];
    for (int i = 0; i < count; ++i)
    {
        next[i] = std::move(items[i]);
    }
    delete[] items;
    items = next;
    capacity = newCapacity;
}

template <typename T>
void Menu<T>::clearStorage() noexcept
{
    delete[] items;
    items = nullptr;
    count = 0;
    capacity = 0;
}

template <typename T>
void Menu<T>::copyItemsFrom(const Menu& other)
{
    if (other.count == 0)
    {
        items = nullptr;
        count = 0;
        capacity = 0;
        return;
    }
    items = new MenuItem<T>[other.capacity];
    for (int i = 0; i < other.count; ++i)
    {
        items[i] = other.items[i];
    }
    count = other.count;
    capacity = other.capacity;
}

template <typename T>
Menu<T>::Menu(const std::string& title, T& targetObj, const std::string& exitLabel)
    : title(title),
      exitLabel(exitLabel),
      target(&targetObj),
      items(nullptr),
      count(0),
      capacity(0)
{
    if (title.empty())
    {
        throw InputException(11, "Menu", "Menu title cannot be empty");
    }
}

template <typename T>
Menu<T>::~Menu()
{
    clearStorage();
}

template <typename T>
Menu<T>::Menu(const Menu& other)
    : title(other.title),
      exitLabel(other.exitLabel),
      target(other.target),
      items(nullptr),
      count(0),
      capacity(0)
{
    copyItemsFrom(other);
}

template <typename T>
Menu<T>& Menu<T>::operator=(const Menu& other)
{
    if (this == &other)
    {
        return *this;
    }
    Menu temp(other);
    std::swap(title, temp.title);
    std::swap(exitLabel, temp.exitLabel);
    std::swap(target, temp.target);
    std::swap(items, temp.items);
    std::swap(count, temp.count);
    std::swap(capacity, temp.capacity);
    return *this;
}

template <typename T>
Menu<T>::Menu(Menu&& other) noexcept
    : title(std::move(other.title)),
      exitLabel(std::move(other.exitLabel)),
      target(other.target),
      items(other.items),
      count(other.count),
      capacity(other.capacity)
{
    other.target = nullptr;
    other.items = nullptr;
    other.count = 0;
    other.capacity = 0;
}

template <typename T>
Menu<T>& Menu<T>::operator=(Menu&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    clearStorage();
    title = std::move(other.title);
    exitLabel = std::move(other.exitLabel);
    target = other.target;
    items = other.items;
    count = other.count;
    capacity = other.capacity;
    other.target = nullptr;
    other.items = nullptr;
    other.count = 0;
    other.capacity = 0;
    return *this;
}

template <typename T>
Menu<T>& Menu<T>::addItem(const std::string& itemTitle, std::function<void(T&)> action)
{
    if (itemTitle.empty())
    {
        throw InputException(12, "Menu", "Menu item title cannot be empty");
    }
    if (!action)
    {
        throw InputException(13, "Menu", "Menu item action is not set");
    }
    if (count == capacity)
    {
        grow();
    }
    items[count++] = MenuItem<T>(itemTitle, std::move(action));
    return *this;
}

template <typename T>
int Menu<T>::size() const noexcept
{
    return count;
}

template <typename T>
const MenuItem<T>& Menu<T>::operator[](int index) const
{
    if (index < 0 || index >= count)
    {
        throw ContainerException(203, index, "Menu item index out of range");
    }
    return items[index];
}

template <typename T>
void Menu<T>::display(std::ostream& out) const
{
    out << "\n=== " << title << " ===\n";
    for (int i = 0; i < count; ++i)
    {
        out << " " << (i + 1) << ". " << items[i].title << '\n';
    }
    out << " 0. " << exitLabel << '\n';
}

template <typename T>
int Menu<T>::readChoice(std::istream& in, std::ostream& out) const
{
    std::string line;
    while (true)
    {
        out << "Select option (0-" << count << "): ";
        if (!std::getline(in, line))
        {
            return 0;
        }
        try
        {
            int choice = Input::parseIntStrict(line, "Menu item");
            Input::checkRange(choice, 0, count, "Menu item");
            return choice;
        }
        catch (const InputException& ex)
        {
            out << ex << '\n';
        }
    }
}

template <typename T>
bool Menu<T>::runOnce(std::istream& in, std::ostream& out)
{
    if (target == nullptr)
    {
        throw ContainerException(207, -1, "Menu target object is not initialized");
    }
    display(out);
    int choice = readChoice(in, out);
    if (choice == 0)
    {
        return false;
    }
    try
    {
        items[choice - 1].action(*target);
    }
    catch (const AppException& ex)
    {
        out << ex << '\n';
    }
    catch (const std::exception& ex)
    {
        out << "[Error] " << ex.what() << '\n';
    }
    return true;
}

template <typename T>
void Menu<T>::run(std::istream& in, std::ostream& out)
{
    while (runOnce(in, out))
    {
    }
}

#endif
