#include "defender.h"
#include "input.h"

Defender::Defender()
    : FieldPlayer(),
      plusMinus(0),
      blockedShots(0)
{
}

Defender::Defender(int number, const std::string& surname, const std::string& name,
                   const Date& birthDate, Position position, int height, int weight,
                   Hand hand, Status status, bool active, const Date& contractEnd,
                   int plusMinus, int blockedShots)
    : FieldPlayer(number, surname, name, birthDate, position, height, weight,
                  hand, status, active, contractEnd),
      plusMinus(plusMinus),
      blockedShots(blockedShots)
{
}

int Defender::getPlusMinus() const noexcept
{
    return plusMinus;
}

int Defender::getBlockedShots() const noexcept
{
    return blockedShots;
}

void Defender::setPlusMinus(int value)
{
    plusMinus = value;
}

void Defender::setBlockedShots(int value)
{
    Input::checkRange(value, 0, 10000, "BlockedShots");
    blockedShots = value;
}

double Defender::rating() const
{
    return pointsPerGame();
}

double Defender::seasonRating(int n) const
{
    const SkaterSeason& s = getSeason(n);
    if (s.getGames() <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(s.points()) / static_cast<double>(s.getGames());
}

std::string Defender::dynamicsText(int first, int second) const
{
    return formatSkaterDynamics(first, second);
}

void Defender::write(std::ostream& out) const
{
    FieldPlayer::write(out);
}

void Defender::read(std::istream& in)
{
    FieldPlayer::read(in);
}

void Defender::writeBinary(std::ostream& out) const
{
    FieldPlayer::writeBinary(out);
    binWritePod(out, plusMinus);
    binWritePod(out, blockedShots);
}

void Defender::readBinary(std::istream& in)
{
    FieldPlayer::readBinary(in);
    binReadPod(in, plusMinus);
    binReadPod(in, blockedShots);
}
