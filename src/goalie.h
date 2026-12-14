#ifndef GOALIE_H
#define GOALIE_H

#include "player.h"
#include "seasons.h"
#include <vector>

class Goalie : public Player
{
private:
    int minutes;
    int shots;
    int goalsAgainst;
    int shutouts;
    std::vector<GoalieSeason> seasons;

public:
    Goalie();
    Goalie(int number, const std::string& surname, const std::string& name,
           const Date& birthDate, int height, int weight,
           Hand hand, Status status, bool active, const Date& contractEnd);
    ~Goalie() override = default;

    int getMinutes() const noexcept;
    int getShots() const noexcept;
    int getGoalsAgainst() const noexcept;
    int getShutouts() const noexcept;
    const GoalieSeason& getSeason(int index) const;

    double gaa() const;
    double savePercent() const;

    void addSeason(const GoalieSeason& season);
    void removeSeason(int index) override;
    Goalie& operator+=(const GoalieSeason& season);
    int bestSeason() const;

    double rating() const override;
    double seasonRating(int n) const override;
    int seasonYear(int n) const override;
    std::string seasonToString(int i) const override;
    void addSeasonFromString(const std::string& text) override;
    std::string dynamicsText(int first, int second) const override;
    bool hasField(Field field) const override;
    double fieldNumber(Field field) const override;
    std::string fieldText(Field field) const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
    void writeBinary(std::ostream& out) const override;
    void readBinary(std::istream& in) override;
};

#endif
