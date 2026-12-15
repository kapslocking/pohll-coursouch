#include "goalie.h"
#include <sstream>

Goalie::Goalie()
    : Player(),
      minutes(0),
      shots(0),
      goalsAgainst(0),
      shutouts(0),
      seasons()
{
    position = Position::Goalie;
}

Goalie::Goalie(int number, const std::string& surname, const std::string& name,
               const Date& birthDate, int height, int weight,
               Hand hand, Status status, bool active, const Date& contractEnd)
    : Player(number, surname, name, birthDate, Position::Goalie, height, weight,
             hand, status, active, contractEnd),
      minutes(0),
      shots(0),
      goalsAgainst(0),
      shutouts(0),
      seasons()
{
}

int Goalie::getMinutes() const noexcept
{
    return minutes;
}

int Goalie::getShots() const noexcept
{
    return shots;
}

int Goalie::getGoalsAgainst() const noexcept
{
    return goalsAgainst;
}

int Goalie::getShutouts() const noexcept
{
    return shutouts;
}

const GoalieSeason& Goalie::getSeason(int index) const
{
    if (index < 0 || index >= static_cast<int>(seasons.size()))
    {
        throw ContainerException(203, index, "Goalie season index out of range");
    }
    return seasons[static_cast<std::size_t>(index)];
}

double Goalie::gaa() const
{
    if (minutes <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(goalsAgainst) * 60.0 / static_cast<double>(minutes);
}

double Goalie::savePercent() const
{
    if (shots <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(shots - goalsAgainst) * 100.0 / static_cast<double>(shots);
}

void Goalie::addSeason(const GoalieSeason& season)
{
    seasons.push_back(season);
    minutes += season.getMinutes();
    shots += season.getShots();
    goalsAgainst += season.getGoalsAgainst();
    shutouts += season.getShutouts();
    addToTotals(season.getGames(), 0);
}

void Goalie::removeSeason(int index)
{
    if (index < 0 || index >= static_cast<int>(seasons.size()))
    {
        throw ContainerException(203, index, "Goalie season index out of range");
    }
    const GoalieSeason& season = seasons[static_cast<std::size_t>(index)];
    minutes -= season.getMinutes();
    shots -= season.getShots();
    goalsAgainst -= season.getGoalsAgainst();
    shutouts -= season.getShutouts();
    subtractFromTotals(season.getGames(), 0);
    seasons.erase(seasons.begin() + index);
}

Goalie& Goalie::operator+=(const GoalieSeason& season)
{
    addSeason(season);
    return *this;
}

int Goalie::bestSeason() const
{
    if (seasonsCount == 0)
    {
        return -1;
    }
    int best = 0;
    for (int i = 1; i < seasonsCount; ++i)
    {
        if (seasonRating(i) > seasonRating(best))
        {
            best = i;
        }
    }
    return best;
}

double Goalie::rating() const
{
    if (games <= 0)
    {
        return 0.0;
    }
    return savePercent() - gaa() * 5.0;
}

double Goalie::seasonRating(int n) const
{
    const GoalieSeason& s = getSeason(n);
    return s.savePercent() - s.gaa() * 5.0;
}

int Goalie::seasonYear(int n) const
{
    return getSeason(n).getYear();
}

std::string Goalie::seasonToString(int i) const
{
    return getSeason(i).toString();
}

void Goalie::addSeasonFromString(const std::string& text)
{
    addSeason(GoalieSeason::fromString(text));
}

std::string Goalie::dynamicsText(int first, int second) const
{
    const GoalieSeason& a = getSeason(first);
    const GoalieSeason& b = getSeason(second);
    double r1 = seasonRating(first);
    double r2 = seasonRating(second);
    double diff = r2 - r1;

    std::ostringstream ss;
    ss << " " << padRight("Season", 8) << padLeft("Games", 6) << padLeft("Minutes", 9)
       << padLeft("Shots", 9) << padLeft("GoalsAgainst", 14) << padLeft("Shutouts", 10)
       << padLeft("GAA", 9) << padLeft("SV%", 9) << padLeft("Rating", 10) << '\n';
    ss << " " << padRight(seasonLabel(a.getYear()), 8)
       << padLeft(std::to_string(a.getGames()), 6)
       << padLeft(std::to_string(a.getMinutes()), 9)
       << padLeft(std::to_string(a.getShots()), 9)
       << padLeft(std::to_string(a.getGoalsAgainst()), 14)
       << padLeft(std::to_string(a.getShutouts()), 10)
       << padLeft(formatTwo(a.gaa()), 9)
       << padLeft(formatTwo(a.savePercent()), 9)
       << padLeft(formatTwo(r1), 10) << '\n';
    ss << " " << padRight(seasonLabel(b.getYear()), 8)
       << padLeft(std::to_string(b.getGames()), 6)
       << padLeft(std::to_string(b.getMinutes()), 9)
       << padLeft(std::to_string(b.getShots()), 9)
       << padLeft(std::to_string(b.getGoalsAgainst()), 14)
       << padLeft(std::to_string(b.getShutouts()), 10)
       << padLeft(formatTwo(b.gaa()), 9)
       << padLeft(formatTwo(b.savePercent()), 9)
       << padLeft(formatTwo(r2), 10) << '\n';
    ss << "Rating change " << seasonLabel(a.getYear()) << " -> " << seasonLabel(b.getYear())
       << ": " << (diff >= 0.0 ? "+" : "") << formatTwo(diff)
       << "   (rating = SV% - GAA * 5)";
    return ss.str();
}

bool Goalie::hasField(Field field) const
{
    if (field == Field::Gaa || field == Field::SavePercent || field == Field::Shutouts)
    {
        return true;
    }
    return Player::hasField(field);
}

double Goalie::fieldNumber(Field field) const
{
    switch (field)
    {
        case Field::Gaa:
            return gaa();
        case Field::SavePercent:
            return savePercent();
        case Field::Shutouts:
            return static_cast<double>(shutouts);
        default:
            return Player::fieldNumber(field);
    }
}

std::string Goalie::fieldText(Field field) const
{
    switch (field)
    {
        case Field::Gaa:
            return formatTwo(gaa());
        case Field::SavePercent:
            return formatTwo(savePercent());
        case Field::Shutouts:
            return std::to_string(shutouts);
        default:
            return Player::fieldText(field);
    }
}

void Goalie::write(std::ostream& out) const
{
    Player::write(out);
}

void Goalie::read(std::istream& in)
{
    Player::read(in);
    position = Position::Goalie;
}

void Goalie::writeBinary(std::ostream& out) const
{
    Player::writeBinary(out);
    binWritePod(out, seasonsCount);
    for (const GoalieSeason& s : seasons)
    {
        s.writeBinary(out);
    }
}

void Goalie::readBinary(std::istream& in)
{
    Player::readBinary(in);
    seasons.clear();
    minutes = 0;
    shots = 0;
    goalsAgainst = 0;
    shutouts = 0;
    games = 0;
    penaltyMinutes = 0;
    seasonsCount = 0;

    int count = 0;
    binReadPod(in, count);
    if (count < 0 || count > 100)
    {
        throw FileException(111, "binary", 0, "Invalid goalie seasons count in binary file");
    }
    for (int i = 0; i < count; ++i)
    {
        GoalieSeason gs;
        gs.readBinary(in);
        addSeason(gs);
    }
}
