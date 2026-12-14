#ifndef UNDO_CPP
#define UNDO_CPP

#include "undo.h"
#include "algorithms.cpp"
#include "deque.cpp"

template <typename T>
UndoRecord<T>::UndoRecord()
    : kind(UndoKind::Add),
      targetNumber(0),
      snapshot(),
      description()
{
}

template <typename T>
UndoRecord<T>::UndoRecord(UndoKind kind, int targetNumber, const T& snapshot, const std::string& description)
    : kind(kind),
      targetNumber(targetNumber),
      snapshot(snapshot),
      description(description)
{
}

template <typename T>
UndoRecord<T> UndoRecord<T>::makeAdd(int addedNumber, const std::string& desc)
{
    return UndoRecord<T>(UndoKind::Add, addedNumber, T(), desc);
}

template <typename T>
UndoRecord<T> UndoRecord<T>::makeRemove(const T& removedPlayer, const std::string& desc)
{
    return UndoRecord<T>(UndoKind::Remove, removedPlayer.getNumber(), removedPlayer, desc);
}

template <typename T>
UndoRecord<T> UndoRecord<T>::makeEdit(int currentNumber, const T& beforePlayer, const std::string& desc)
{
    return UndoRecord<T>(UndoKind::Edit, currentNumber, beforePlayer, desc);
}

template <typename T>
UndoKind UndoRecord<T>::getKind() const noexcept
{
    return kind;
}

template <typename T>
int UndoRecord<T>::getTargetNumber() const noexcept
{
    return targetNumber;
}

template <typename T>
const T& UndoRecord<T>::getSnapshot() const noexcept
{
    return snapshot;
}

template <typename T>
const std::string& UndoRecord<T>::getDescription() const noexcept
{
    return description;
}

template <typename T>
void UndoRecord<T>::apply(Deque<T>& deq) const
{
    if (kind == UndoKind::Add)
    {
        int num = targetNumber;
        auto it = Algorithms::findIf(deq.begin(), deq.end(), [num](const T& item)
        {
            return item.getNumber() == num;
        });
        if (it != deq.end())
        {
            deq.erase(it);
        }
        return;
    }
    if (kind == UndoKind::Remove)
    {
        deq.pushBack(snapshot);
        return;
    }
    int num = targetNumber;
    auto it = Algorithms::findIf(deq.begin(), deq.end(), [num](const T& item)
    {
        return item.getNumber() == num;
    });
    if (it != deq.end())
    {
        *it = snapshot;
    }
}

#endif
