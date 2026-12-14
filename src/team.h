#ifndef TEAM_H
#define TEAM_H

#include "algorithms.h"
#include "deque.h"
#include "exceptions.h"
#include "file_manager.h"
#include "goalie.h"
#include "input.h"
#include "positions.h"
#include "stack.h"
#include "undo.h"
#include <deque>
#include <iostream>
#include <string>

class Team
{
private:
    Deque<Goalie> goalies;
    Deque<LeftDefender> leftDefenders;
    Deque<RightDefender> rightDefenders;
    Deque<CenterForward> centerForwards;
    Deque<LeftForward> leftForwards;
    Deque<RightForward> rightForwards;

    Stack<UndoRecord<Goalie>> goalieUndo;
    Stack<UndoRecord<LeftDefender>> leftDefenderUndo;
    Stack<UndoRecord<RightDefender>> rightDefenderUndo;
    Stack<UndoRecord<CenterForward>> centerForwardUndo;
    Stack<UndoRecord<LeftForward>> leftForwardUndo;
    Stack<UndoRecord<RightForward>> rightForwardUndo;

    std::deque<std::string> actionHistory;

    static bool matches(const Player& player, Field field, Op op, const std::string& value);
    static bool comesBefore(const Player& a, const Player& b, Field field, bool ascending);
    static std::string promptReportFileName(const char* defaultFile);
    static std::string readFieldValue(Field field);
    static void loadPlayersFileInto(Team& target, const std::string& playersPath);
    static void loadSeasonsInto(Team& target, const std::string& seasonsPath, bool ignoreUnknownPlayers);

    template <typename T>
    static void saveReportToFile(const Deque<T>& deq, const std::string& header, const char* defaultFile);

    void recordHistory(const std::string& entry);

    template <typename T>
    static bool dequeHasNumber(const Deque<T>& deq, int number) noexcept;

    template <typename T>
    static Deque<T> findStepInDeque(const Deque<T>& deq, const std::string& roleTitle, const std::string& criteria);

public:
    Team();
    ~Team() = default;
    Team(const Team&) = delete;
    Team& operator=(const Team&) = delete;
    Team(Team&& other) noexcept = default;
    Team& operator=(Team&& other) noexcept = default;

    Deque<Goalie>& getGoalies() noexcept;
    Deque<LeftDefender>& getLeftDefenders() noexcept;
    Deque<RightDefender>& getRightDefenders() noexcept;
    Deque<CenterForward>& getCenterForwards() noexcept;
    Deque<LeftForward>& getLeftForwards() noexcept;
    Deque<RightForward>& getRightForwards() noexcept;

    const Deque<Goalie>& getGoalies() const noexcept;
    const Deque<LeftDefender>& getLeftDefenders() const noexcept;
    const Deque<RightDefender>& getRightDefenders() const noexcept;
    const Deque<CenterForward>& getCenterForwards() const noexcept;
    const Deque<LeftForward>& getLeftForwards() const noexcept;
    const Deque<RightForward>& getRightForwards() const noexcept;

    Stack<UndoRecord<Goalie>>& getGoalieUndo() noexcept;
    Stack<UndoRecord<LeftDefender>>& getLeftDefenderUndo() noexcept;
    Stack<UndoRecord<RightDefender>>& getRightDefenderUndo() noexcept;
    Stack<UndoRecord<CenterForward>>& getCenterForwardUndo() noexcept;
    Stack<UndoRecord<LeftForward>>& getLeftForwardUndo() noexcept;
    Stack<UndoRecord<RightForward>>& getRightForwardUndo() noexcept;

    bool hasNumber(int number) const noexcept;
    int size() const noexcept;
    void clear() noexcept;

    const std::deque<std::string>& getActionHistory() const noexcept;
    void printHistory(std::ostream& out = std::cout) const;
    void logExternalAction(const std::string& description);

    template <typename T>
    static void printRole(const Deque<T>& deq, std::ostream& out = std::cout);

    template <typename T>
    void addToRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack, const T& player, bool trackUndo = true);

    template <typename T>
    void removeFromRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack, int number);

    template <typename T>
    void editInRole(Deque<T>& deq,
                    Stack<UndoRecord<T>>& undoStack,
                    const std::string& playersPath,
                    const std::string& seasonsPath);

    template <typename T>
    void addSeasonInRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack);

    template <typename T>
    void removeSeasonInRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack);

    template <typename T>
    static Deque<T> findInRole(const Deque<T>& deq, const std::string& roleTitle);

    template <typename T>
    Deque<T> sortRole(const Deque<T>& deq, const std::string& roleTitle);

    template <typename T>
    Deque<T> findBestWorstInRole(const Deque<T>& deq, const std::string& roleTitle);

    template <typename T>
    static void suggestReplacementInRole(const Deque<T>& deq, int number);

    template <typename T>
    static void showRatingChangeInRole(Deque<T>& deq, int number);

    template <typename T>
    void undoRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack);

    void print(std::ostream& out = std::cout) const;
    void loadFromFile(const std::string& playersPath, const std::string& seasonsPath, bool ignoreUnknownSeasons = false);
    void loadAllRoleFiles(const std::string& dataDir, const std::string& seasonsPath);
    void saveToFile(const std::string& playersPath, const std::string& seasonsPath) const;
    void loadFromBinary(const std::string& binaryPath);
    void saveToBinary(const std::string& binaryPath) const;

    friend std::ostream& operator<<(std::ostream& out, const Team& team);
};

#endif
