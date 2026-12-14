#ifndef FORWARD_H
#define FORWARD_H

#include "field_player.h"

class Forward : public FieldPlayer
{
protected:
    int shotsOnGoal;
    int gameWinningGoals;

public:
    Forward();
    Forward(int number, const std::string& surname, const std::string& name,
            const Date& birthDate, Position position, int height, int weight,
            Hand hand, Status status, bool active, const Date& contractEnd,
            int shotsOnGoal = 0, int gameWinningGoals = 0);

    int getShotsOnGoal() const noexcept;
    int getGameWinningGoals() const noexcept;
    void setShotsOnGoal(int value);
    void setGameWinningGoals(int value);

    double rating() const override;
    double seasonRating(int n) const override;
    std::string dynamicsText(int first, int second) const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
    void writeBinary(std::ostream& out) const override;
    void readBinary(std::istream& in) override;
};

#endif
