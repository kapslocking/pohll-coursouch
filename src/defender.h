#ifndef DEFENDER_H
#define DEFENDER_H

#include "field_player.h"

class Defender : public FieldPlayer
{
protected:
    int plusMinus;
    int blockedShots;

public:
    Defender();
    Defender(int number, const std::string& surname, const std::string& name,
             const Date& birthDate, Position position, int height, int weight,
             Hand hand, Status status, bool active, const Date& contractEnd,
             int plusMinus = 0, int blockedShots = 0);

    int getPlusMinus() const noexcept;
    int getBlockedShots() const noexcept;
    void setPlusMinus(int value);
    void setBlockedShots(int value);

    double rating() const override;
    double seasonRating(int n) const override;
    std::string dynamicsText(int first, int second) const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
    void writeBinary(std::ostream& out) const override;
    void readBinary(std::istream& in) override;
};

#endif
