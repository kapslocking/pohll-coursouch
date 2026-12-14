#ifndef TYPES_H
#define TYPES_H

#include "exceptions.h"
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

constexpr int FIELD_COUNT = 22;
constexpr int MAX_HISTORY = 50;

constexpr const char* DEFAULT_PLAYERS_FILE = "players.txt";
constexpr const char* DEFAULT_SEASONS_FILE = "seasons.txt";
constexpr const char* DEFAULT_BINARY_FILE  = "team.bin";
constexpr const char* DEFAULT_SEARCH_FILE  = "search_result.txt";
constexpr const char* DEFAULT_SORT_FILE    = "sorted_result.txt";

enum class Position
{
    Goalie = 1,
    LeftDefender,
    RightDefender,
    CenterForward,
    LeftForward,
    RightForward
};

enum class Hand
{
    Left,
    Right
};

enum class Status
{
    Ready,
    Injured,
    Suspended
};

enum class Op
{
    Equal = 1,
    NotEqual,
    Less,
    LessOrEqual,
    Greater,
    GreaterOrEqual
};

enum class Field
{
    Number = 1,
    Surname,
    Name,
    BirthDate,
    Age,
    Position,
    Height,
    Weight,
    Hand,
    Status,
    Active,
    ContractEnd,
    ContractDays,
    Games,
    PenaltyMinutes,
    Goals,
    Assists,
    Points,
    Rating,
    Gaa,
    SavePercent,
    Shutouts
};

std::string positionToString(Position position);
std::string handToString(Hand hand);
std::string statusToString(Status status);

Position positionFromString(const std::string& text);
Hand handFromString(const std::string& text);
Status statusFromString(const std::string& text);
bool parseBoolToken(const std::string& raw);

bool isDefenderPosition(Position pos);
bool isForwardPosition(Position pos);
bool isFieldPosition(Position pos);

std::string fieldName(Field field);
std::string opName(Op op);

bool isNumericField(Field field);
bool isDateField(Field field);
bool isEditableField(Field field);

std::string seasonLabel(int year);
std::string translit(const std::string& text);
std::string formatTwo(double value);
std::string padRight(const std::string& text, std::size_t width);
std::string padLeft(const std::string& text, std::size_t width);
std::string positionFileName(Position pos);
std::string dirPrefixFromPath(const std::string& fullPath);

template <typename T>
void binWritePod(std::ostream& out, const T& value);

template <typename T>
void binReadPod(std::istream& in, T& value);

void binWriteString(std::ostream& out, const std::string& text);
std::string binReadString(std::istream& in);

#endif
