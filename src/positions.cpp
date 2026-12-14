#include "positions.h"
#include "input.h"

LeftDefender::LeftDefender()
    : Defender()
{
    position = Position::LeftDefender;
}

LeftDefender::LeftDefender(int number, const std::string& surname, const std::string& name,
                           const Date& birthDate, int height, int weight,
                           Hand hand, Status status, bool active, const Date& contractEnd,
                           int plusMinus, int blockedShots)
    : Defender(number, surname, name, birthDate, Position::LeftDefender, height, weight,
               hand, status, active, contractEnd, plusMinus, blockedShots)
{
}

RightDefender::RightDefender()
    : Defender()
{
    position = Position::RightDefender;
}

RightDefender::RightDefender(int number, const std::string& surname, const std::string& name,
                             const Date& birthDate, int height, int weight,
                             Hand hand, Status status, bool active, const Date& contractEnd,
                             int plusMinus, int blockedShots)
    : Defender(number, surname, name, birthDate, Position::RightDefender, height, weight,
               hand, status, active, contractEnd, plusMinus, blockedShots)
{
}

CenterForward::CenterForward()
    : Forward(),
      faceoffsWon(0),
      faceoffsTotal(0)
{
    position = Position::CenterForward;
}

CenterForward::CenterForward(int number, const std::string& surname, const std::string& name,
                             const Date& birthDate, int height, int weight,
                             Hand hand, Status status, bool active, const Date& contractEnd,
                             int shotsOnGoal, int gameWinningGoals,
                             int faceoffsWon, int faceoffsTotal)
    : Forward(number, surname, name, birthDate, Position::CenterForward, height, weight,
              hand, status, active, contractEnd, shotsOnGoal, gameWinningGoals),
      faceoffsWon(faceoffsWon),
      faceoffsTotal(faceoffsTotal)
{
}

int CenterForward::getFaceoffsWon() const noexcept
{
    return faceoffsWon;
}

int CenterForward::getFaceoffsTotal() const noexcept
{
    return faceoffsTotal;
}

void CenterForward::setFaceoffs(int won, int total)
{
    Input::checkRange(total, 0, 50000, "FaceoffsTotal");
    Input::checkRange(won, 0, total, "FaceoffsWon");
    faceoffsWon = won;
    faceoffsTotal = total;
}

double CenterForward::faceoffWinPercent() const
{
    if (faceoffsTotal <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(faceoffsWon) * 100.0 / static_cast<double>(faceoffsTotal);
}

double CenterForward::rating() const
{
    return Forward::rating();
}

double CenterForward::seasonRating(int n) const
{
    return Forward::seasonRating(n);
}

std::string CenterForward::dynamicsText(int first, int second) const
{
    return Forward::dynamicsText(first, second);
}

void CenterForward::write(std::ostream& out) const
{
    Forward::write(out);
}

void CenterForward::read(std::istream& in)
{
    Forward::read(in);
    position = Position::CenterForward;
}

void CenterForward::writeBinary(std::ostream& out) const
{
    Forward::writeBinary(out);
    binWritePod(out, faceoffsWon);
    binWritePod(out, faceoffsTotal);
}

void CenterForward::readBinary(std::istream& in)
{
    Forward::readBinary(in);
    binReadPod(in, faceoffsWon);
    binReadPod(in, faceoffsTotal);
}

LeftForward::LeftForward()
    : Forward()
{
    position = Position::LeftForward;
}

LeftForward::LeftForward(int number, const std::string& surname, const std::string& name,
                         const Date& birthDate, int height, int weight,
                         Hand hand, Status status, bool active, const Date& contractEnd,
                         int shotsOnGoal, int gameWinningGoals)
    : Forward(number, surname, name, birthDate, Position::LeftForward, height, weight,
              hand, status, active, contractEnd, shotsOnGoal, gameWinningGoals)
{
}

RightForward::RightForward()
    : Forward()
{
    position = Position::RightForward;
}

RightForward::RightForward(int number, const std::string& surname, const std::string& name,
                           const Date& birthDate, int height, int weight,
                           Hand hand, Status status, bool active, const Date& contractEnd,
                           int shotsOnGoal, int gameWinningGoals)
    : Forward(number, surname, name, birthDate, Position::RightForward, height, weight,
              hand, status, active, contractEnd, shotsOnGoal, gameWinningGoals)
{
}
