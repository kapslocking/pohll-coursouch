#include "forward.h"
#include "input.h"

Forward::Forward()
    : FieldPlayer(),
      shotsOnGoal(0),
      gameWinningGoals(0)
{
}

Forward::Forward(int number, const std::string& surname, const std::string& name,
                 const Date& birthDate, Position position, int height, int weight,
                 Hand hand, Status status, bool active, const Date& contractEnd,
                 int shotsOnGoal, int gameWinningGoals)
    : FieldPlayer(number, surname, name, birthDate, position, height, weight,
                  hand, status, active, contractEnd),
      shotsOnGoal(shotsOnGoal),
      gameWinningGoals(gameWinningGoals)
{
}

int Forward::getShotsOnGoal() const noexcept
{
    return shotsOnGoal;
}

int Forward::getGameWinningGoals() const noexcept
{
    return gameWinningGoals;
}

void Forward::setShotsOnGoal(int value)
{
    Input::checkRange(value, 0, 20000, "ShotsOnGoal");
    shotsOnGoal = value;
}

void Forward::setGameWinningGoals(int value)
{
    Input::checkRange(value, 0, 1000, "GameWinningGoals");
    gameWinningGoals = value;
}

double Forward::rating() const
{
    return pointsPerGame();
}

double Forward::seasonRating(int n) const
{
    const SkaterSeason& s = getSeason(n);
    if (s.getGames() <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(s.points()) / static_cast<double>(s.getGames());
}

std::string Forward::dynamicsText(int first, int second) const
{
    return formatSkaterDynamics(first, second);
}

void Forward::write(std::ostream& out) const
{
    FieldPlayer::write(out);
}

void Forward::read(std::istream& in)
{
    FieldPlayer::read(in);
}

void Forward::writeBinary(std::ostream& out) const
{
    FieldPlayer::writeBinary(out);
    binWritePod(out, shotsOnGoal);
    binWritePod(out, gameWinningGoals);
}

void Forward::readBinary(std::istream& in)
{
    FieldPlayer::readBinary(in);
    binReadPod(in, shotsOnGoal);
    binReadPod(in, gameWinningGoals);
}
