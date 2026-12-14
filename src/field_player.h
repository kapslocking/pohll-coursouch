#ifndef FIELD_PLAYER_H
#define FIELD_PLAYER_H

#include "player.h"
#include "seasons.h"
#include <vector>

class FieldPlayer : public Player
{
protected:
    int goals;
    int assists;
    std::vector<SkaterSeason> seasons;

    std::string formatSkaterDynamics(int first, int second) const;

public:
    FieldPlayer();
    FieldPlayer(int number, const std::string& surname, const std::string& name,
                const Date& birthDate, Position position, int height, int weight,
                Hand hand, Status status, bool active, const Date& contractEnd);
    ~FieldPlayer() override = default;

    int getGoals() const noexcept;
    int getAssists() const noexcept;
    const SkaterSeason& getSeason(int index) const;

    int points() const noexcept;
    double pointsPerGame() const;

    void addSeason(const SkaterSeason& season);
    void removeSeason(int index) override;
    FieldPlayer& operator+=(const SkaterSeason& season);
    int bestSeason() const;

    int seasonYear(int n) const override;
    std::string seasonToString(int i) const override;
    void addSeasonFromString(const std::string& text) override;

    bool hasField(Field field) const override;
    double fieldNumber(Field field) const override;
    std::string fieldText(Field field) const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
    void writeBinary(std::ostream& out) const override;
    void readBinary(std::istream& in) override;
};

using Skater = FieldPlayer;

#endif
