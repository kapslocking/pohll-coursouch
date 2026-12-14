#ifndef POSITIONS_H
#define POSITIONS_H

#include "defender.h"
#include "forward.h"

class LeftDefender : public Defender
{
public:
    LeftDefender();
    LeftDefender(int number, const std::string& surname, const std::string& name,
                 const Date& birthDate, int height, int weight,
                 Hand hand, Status status, bool active, const Date& contractEnd,
                 int plusMinus = 0, int blockedShots = 0);
};

class RightDefender : public Defender
{
public:
    RightDefender();
    RightDefender(int number, const std::string& surname, const std::string& name,
                  const Date& birthDate, int height, int weight,
                  Hand hand, Status status, bool active, const Date& contractEnd,
                  int plusMinus = 0, int blockedShots = 0);
};

class CenterForward : public Forward
{
private:
    int faceoffsWon;
    int faceoffsTotal;

public:
    CenterForward();
    CenterForward(int number, const std::string& surname, const std::string& name,
                  const Date& birthDate, int height, int weight,
                  Hand hand, Status status, bool active, const Date& contractEnd,
                  int shotsOnGoal = 0, int gameWinningGoals = 0,
                  int faceoffsWon = 0, int faceoffsTotal = 0);

    int getFaceoffsWon() const noexcept;
    int getFaceoffsTotal() const noexcept;
    void setFaceoffs(int won, int total);

    double faceoffWinPercent() const;

    double rating() const override;
    double seasonRating(int n) const override;
    std::string dynamicsText(int first, int second) const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
    void writeBinary(std::ostream& out) const override;
    void readBinary(std::istream& in) override;
};

class LeftForward : public Forward
{
public:
    LeftForward();
    LeftForward(int number, const std::string& surname, const std::string& name,
                const Date& birthDate, int height, int weight,
                Hand hand, Status status, bool active, const Date& contractEnd,
                int shotsOnGoal = 0, int gameWinningGoals = 0);
};

class RightForward : public Forward
{
public:
    RightForward();
    RightForward(int number, const std::string& surname, const std::string& name,
                 const Date& birthDate, int height, int weight,
                 Hand hand, Status status, bool active, const Date& contractEnd,
                 int shotsOnGoal = 0, int gameWinningGoals = 0);
};

#endif
