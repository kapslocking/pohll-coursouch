#include "field_player.h"
#include <sstream>

FieldPlayer::FieldPlayer()
    : Player(),
      goals(0),
      assists(0),
      seasons()
{
}

FieldPlayer::FieldPlayer(int number, const std::string& surname, const std::string& name,
                         const Date& birthDate, Position position, int height, int weight,
                         Hand hand, Status status, bool active, const Date& contractEnd)
    : Player(number, surname, name, birthDate, position, height, weight,
             hand, status, active, contractEnd),
      goals(0),
      assists(0),
      seasons()
{
}

int FieldPlayer::getGoals() const noexcept
{
    return goals;
}

int FieldPlayer::getAssists() const noexcept
{
    return assists;
}

const SkaterSeason& FieldPlayer::getSeason(int index) const
{
    if (index < 0 || index >= static_cast<int>(seasons.size()))
    {
        throw ContainerException(203, index, "Field player season index out of range");
    }
    return seasons[static_cast<std::size_t>(index)];
}

int FieldPlayer::points() const noexcept
{
    return goals + assists;
}

double FieldPlayer::pointsPerGame() const
{
    if (games <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(points()) / static_cast<double>(games);
}

void FieldPlayer::addSeason(const SkaterSeason& season)
{
    seasons.push_back(season);
    goals += season.getGoals();
    assists += season.getAssists();
    addToTotals(season.getGames(), season.getPenaltyMinutes());
}

void FieldPlayer::removeSeason(int index)
{
    if (index < 0 || index >= static_cast<int>(seasons.size()))
    {
        throw ContainerException(203, index, "Field player season index out of range");
    }
    const SkaterSeason& season = seasons[static_cast<std::size_t>(index)];
    goals -= season.getGoals();
    assists -= season.getAssists();
    subtractFromTotals(season.getGames(), season.getPenaltyMinutes());
    seasons.erase(seasons.begin() + index);
}

FieldPlayer& FieldPlayer::operator+=(const SkaterSeason& season)
{
    addSeason(season);
    return *this;
}

int FieldPlayer::bestSeason() const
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

int FieldPlayer::seasonYear(int n) const
{
    return getSeason(n).getYear();
}

std::string FieldPlayer::seasonToString(int i) const
{
    return getSeason(i).toString();
}

void FieldPlayer::addSeasonFromString(const std::string& text)
{
    addSeason(SkaterSeason::fromString(text));
}

bool FieldPlayer::hasField(Field field) const
{
    if (field == Field::Goals || field == Field::Assists || field == Field::Points)
    {
        return true;
    }
    return Player::hasField(field);
}

double FieldPlayer::fieldNumber(Field field) const
{
    switch (field)
    {
        case Field::Goals:
            return static_cast<double>(goals);
        case Field::Assists:
            return static_cast<double>(assists);
        case Field::Points:
            return static_cast<double>(points());
        default:
            return Player::fieldNumber(field);
    }
}

std::string FieldPlayer::fieldText(Field field) const
{
    switch (field)
    {
        case Field::Goals:
            return std::to_string(goals);
        case Field::Assists:
            return std::to_string(assists);
        case Field::Points:
            return std::to_string(points());
        default:
            return Player::fieldText(field);
    }
}

std::string FieldPlayer::formatSkaterDynamics(int first, int second) const
{
    const SkaterSeason& a = getSeason(first);
    const SkaterSeason& b = getSeason(second);
    double r1 = seasonRating(first);
    double r2 = seasonRating(second);
    double diff = r2 - r1;

    std::ostringstream ss;
    ss << " " << padRight("Season", 8) << padLeft("Games", 6) << padLeft("Goals", 7)
       << padLeft("Assists", 11) << padLeft("Points", 7) << padLeft("Rating", 10) << '\n';
    ss << " " << padRight(seasonLabel(a.getYear()), 8)
       << padLeft(std::to_string(a.getGames()), 6)
       << padLeft(std::to_string(a.getGoals()), 7)
       << padLeft(std::to_string(a.getAssists()), 11)
       << padLeft(std::to_string(a.points()), 7)
       << padLeft(formatTwo(r1), 10) << '\n';
    ss << " " << padRight(seasonLabel(b.getYear()), 8)
       << padLeft(std::to_string(b.getGames()), 6)
       << padLeft(std::to_string(b.getGoals()), 7)
       << padLeft(std::to_string(b.getAssists()), 11)
       << padLeft(std::to_string(b.points()), 7)
       << padLeft(formatTwo(r2), 10) << '\n';
    ss << "Rating change " << seasonLabel(a.getYear()) << " -> " << seasonLabel(b.getYear())
       << ": " << (diff >= 0.0 ? "+" : "") << formatTwo(diff)
       << "   (rating = points per game)";
    return ss.str();
}

void FieldPlayer::write(std::ostream& out) const
{
    Player::write(out);
}

void FieldPlayer::read(std::istream& in)
{
    Player::read(in);
}

void FieldPlayer::writeBinary(std::ostream& out) const
{
    Player::writeBinary(out);
    binWritePod(out, seasonsCount);
    for (const SkaterSeason& s : seasons)
    {
        s.writeBinary(out);
    }
}

void FieldPlayer::readBinary(std::istream& in)
{
    Player::readBinary(in);
    seasons.clear();
    goals = 0;
    assists = 0;
    games = 0;
    penaltyMinutes = 0;
    seasonsCount = 0;

    int count = 0;
    binReadPod(in, count);
    if (count < 0 || count > 100)
    {
        throw FileException(111, "binary", 0, "Invalid field player seasons count in binary file");
    }
    for (int i = 0; i < count; ++i)
    {
        SkaterSeason ss;
        ss.readBinary(in);
        addSeason(ss);
    }
}
