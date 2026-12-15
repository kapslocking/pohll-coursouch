#ifndef UNDO_H
#define UNDO_H

#include "algorithms.h"
#include "deque.h"
#include <string>

enum class UndoKind
{
    Add,
    Remove,
    Edit
};

template <typename T>
class UndoRecord
{
private:
    UndoKind kind;
    int targetNumber;
    T snapshot;
    int index;
    std::string description;

public:
    UndoRecord();
    UndoRecord(UndoKind kind, int targetNumber, const T& snapshot, const std::string& description, int index = 0);

    static UndoRecord<T> makeAdd(int addedNumber, const std::string& desc);
    static UndoRecord<T> makeRemove(const T& removedPlayer, int index, const std::string& desc);
    static UndoRecord<T> makeEdit(int currentNumber, const T& beforePlayer, const std::string& desc);

    UndoKind getKind() const noexcept;
    int getTargetNumber() const noexcept;
    const T& getSnapshot() const noexcept;
    const std::string& getDescription() const noexcept;

    void apply(Deque<T>& deq) const;
};

#endif
