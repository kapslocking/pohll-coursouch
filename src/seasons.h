#ifndef SEASONS_H
#define SEASONS_H

#include <iostream>
#include <string>

class SkaterSeason
{
private:
    int year;
    int games;
    int goals;
    int assists;
    int penaltyMinutes;

public:
    SkaterSeason();
    SkaterSeason(int year, int games, int goals, int assists, int penaltyMinutes);

    int getYear() const noexcept;
    int getGames() const noexcept;
    int getGoals() const noexcept;
    int getAssists() const noexcept;
    int getPenaltyMinutes() const noexcept;
    void setAll(int year, int games, int goals, int assists, int penaltyMinutes);

    int points() const noexcept;
    std::string toString() const;
    static SkaterSeason fromString(const std::string& text);

    void writeBinary(std::ostream& out) const;
    void readBinary(std::istream& in);

    bool operator==(const SkaterSeason& other) const noexcept;
    bool operator!=(const SkaterSeason& other) const noexcept;
    bool operator<(const SkaterSeason& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const SkaterSeason& s);
    friend std::istream& operator>>(std::istream& in, SkaterSeason& s);
};

class GoalieSeason
{
private:
    int year;
    int games;
    int minutes;
    int shots;
    int goalsAgainst;
    int shutouts;

public:
    GoalieSeason();
    GoalieSeason(int year, int games, int minutes, int shots, int goalsAgainst, int shutouts);

    int getYear() const noexcept;
    int getGames() const noexcept;
    int getMinutes() const noexcept;
    int getShots() const noexcept;
    int getGoalsAgainst() const noexcept;
    int getShutouts() const noexcept;
    void setAll(int year, int games, int minutes, int shots, int goalsAgainst, int shutouts);

    double gaa() const;
    double savePercent() const;
    std::string toString() const;
    static GoalieSeason fromString(const std::string& text);

    void writeBinary(std::ostream& out) const;
    void readBinary(std::istream& in);

    bool operator==(const GoalieSeason& other) const noexcept;
    bool operator!=(const GoalieSeason& other) const noexcept;
    bool operator<(const GoalieSeason& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const GoalieSeason& s);
    friend std::istream& operator>>(std::istream& in, GoalieSeason& s);
};

#endif
