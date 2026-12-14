#include "seasons.h"
#include "input.h"
#include "types.h"
#include <sstream>

SkaterSeason::SkaterSeason()
    : year(2025),
      games(0),
      goals(0),
      assists(0),
      penaltyMinutes(0)
{
}

SkaterSeason::SkaterSeason(int year, int games, int goals, int assists, int penaltyMinutes)
    : year(2025),
      games(0),
      goals(0),
      assists(0),
      penaltyMinutes(0)
{
    setAll(year, games, goals, assists, penaltyMinutes);
}

int SkaterSeason::getYear() const noexcept
{
    return year;
}

int SkaterSeason::getGames() const noexcept
{
    return games;
}

int SkaterSeason::getGoals() const noexcept
{
    return goals;
}

int SkaterSeason::getAssists() const noexcept
{
    return assists;
}

int SkaterSeason::getPenaltyMinutes() const noexcept
{
    return penaltyMinutes;
}

void SkaterSeason::setAll(int y, int g, int gl, int a, int pim)
{
    Input::checkRange(y, 1950, 2100, "SeasonYear");
    Input::checkRange(g, 0, 200, "Games");
    Input::checkRange(gl, 0, 200, "Goals");
    Input::checkRange(a, 0, 200, "Assists");
    Input::checkRange(pim, 0, 500, "PenaltyMinutes");
    year = y;
    games = g;
    goals = gl;
    assists = a;
    penaltyMinutes = pim;
}

int SkaterSeason::points() const noexcept
{
    return goals + assists;
}

std::string SkaterSeason::toString() const
{
    std::ostringstream ss;
    ss << year << "  " << games << "  " << goals << "  " << assists << "  " << penaltyMinutes;
    return ss.str();
}

SkaterSeason SkaterSeason::fromString(const std::string& text)
{
    std::istringstream ss(text);
    SkaterSeason s;
    ss >> s;
    return s;
}

void SkaterSeason::writeBinary(std::ostream& out) const
{
    binWritePod(out, year);
    binWritePod(out, games);
    binWritePod(out, goals);
    binWritePod(out, assists);
    binWritePod(out, penaltyMinutes);
}

void SkaterSeason::readBinary(std::istream& in)
{
    int y = 0;
    int g = 0;
    int gl = 0;
    int a = 0;
    int pim = 0;
    binReadPod(in, y);
    binReadPod(in, g);
    binReadPod(in, gl);
    binReadPod(in, a);
    binReadPod(in, pim);
    setAll(y, g, gl, a, pim);
}

bool SkaterSeason::operator==(const SkaterSeason& other) const noexcept
{
    return year == other.year && games == other.games &&
           goals == other.goals && assists == other.assists &&
           penaltyMinutes == other.penaltyMinutes;
}

bool SkaterSeason::operator!=(const SkaterSeason& other) const noexcept
{
    return !(*this == other);
}

bool SkaterSeason::operator<(const SkaterSeason& other) const noexcept
{
    return year < other.year;
}

std::ostream& operator<<(std::ostream& out, const SkaterSeason& s)
{
    out << s.toString();
    return out;
}

std::istream& operator>>(std::istream& in, SkaterSeason& s)
{
    std::string y;
    std::string g;
    std::string gl;
    std::string a;
    std::string pim;
    if (!(in >> y >> g >> gl >> a >> pim))
    {
        throw InputException(21, "SkaterSeason", "Not enough fields for skater season");
    }
    s.setAll(Input::parseIntStrict(y, "SeasonYear"),
             Input::parseIntStrict(g, "Games"),
             Input::parseIntStrict(gl, "Goals"),
             Input::parseIntStrict(a, "Assists"),
             Input::parseIntStrict(pim, "PenaltyMinutes"));
    return in;
}

GoalieSeason::GoalieSeason()
    : year(2025),
      games(0),
      minutes(0),
      shots(0),
      goalsAgainst(0),
      shutouts(0)
{
}

GoalieSeason::GoalieSeason(int year, int games, int minutes, int shots, int goalsAgainst, int shutouts)
    : year(2025),
      games(0),
      minutes(0),
      shots(0),
      goalsAgainst(0),
      shutouts(0)
{
    setAll(year, games, minutes, shots, goalsAgainst, shutouts);
}

int GoalieSeason::getYear() const noexcept
{
    return year;
}

int GoalieSeason::getGames() const noexcept
{
    return games;
}

int GoalieSeason::getMinutes() const noexcept
{
    return minutes;
}

int GoalieSeason::getShots() const noexcept
{
    return shots;
}

int GoalieSeason::getGoalsAgainst() const noexcept
{
    return goalsAgainst;
}

int GoalieSeason::getShutouts() const noexcept
{
    return shutouts;
}

void GoalieSeason::setAll(int y, int g, int min, int sh, int ga, int so)
{
    Input::checkRange(y, 1950, 2100, "SeasonYear");
    Input::checkRange(g, 0, 200, "Games");
    Input::checkRange(min, 0, 20000, "Minutes");
    Input::checkRange(sh, 0, 20000, "Shots");
    Input::checkRange(ga, 0, 20000, "GoalsAgainst");
    Input::checkRange(so, 0, g, "Shutouts");
    if (ga > sh && sh > 0)
    {
        throw InputException(22, "GoalsAgainst", "Goals against cannot exceed shots");
    }
    year = y;
    games = g;
    minutes = min;
    shots = sh;
    goalsAgainst = ga;
    shutouts = so;
}

double GoalieSeason::gaa() const
{
    if (minutes <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(goalsAgainst) * 60.0 / static_cast<double>(minutes);
}

double GoalieSeason::savePercent() const
{
    if (shots <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(shots - goalsAgainst) * 100.0 / static_cast<double>(shots);
}

std::string GoalieSeason::toString() const
{
    std::ostringstream ss;
    ss << year << "  " << games << "  " << minutes << "  "
       << shots << "  " << goalsAgainst << "  " << shutouts;
    return ss.str();
}

GoalieSeason GoalieSeason::fromString(const std::string& text)
{
    std::istringstream ss(text);
    GoalieSeason s;
    ss >> s;
    return s;
}

void GoalieSeason::writeBinary(std::ostream& out) const
{
    binWritePod(out, year);
    binWritePod(out, games);
    binWritePod(out, minutes);
    binWritePod(out, shots);
    binWritePod(out, goalsAgainst);
    binWritePod(out, shutouts);
}

void GoalieSeason::readBinary(std::istream& in)
{
    int y = 0;
    int g = 0;
    int min = 0;
    int sh = 0;
    int ga = 0;
    int so = 0;
    binReadPod(in, y);
    binReadPod(in, g);
    binReadPod(in, min);
    binReadPod(in, sh);
    binReadPod(in, ga);
    binReadPod(in, so);
    setAll(y, g, min, sh, ga, so);
}

bool GoalieSeason::operator==(const GoalieSeason& other) const noexcept
{
    return year == other.year && games == other.games &&
           minutes == other.minutes && shots == other.shots &&
           goalsAgainst == other.goalsAgainst && shutouts == other.shutouts;
}

bool GoalieSeason::operator!=(const GoalieSeason& other) const noexcept
{
    return !(*this == other);
}

bool GoalieSeason::operator<(const GoalieSeason& other) const noexcept
{
    return year < other.year;
}

std::ostream& operator<<(std::ostream& out, const GoalieSeason& s)
{
    out << s.toString();
    return out;
}

std::istream& operator>>(std::istream& in, GoalieSeason& s)
{
    std::string y;
    std::string g;
    std::string min;
    std::string sh;
    std::string ga;
    std::string so;
    if (!(in >> y >> g >> min >> sh >> ga >> so))
    {
        throw InputException(21, "GoalieSeason", "Not enough fields for goalie season");
    }
    s.setAll(Input::parseIntStrict(y, "SeasonYear"),
             Input::parseIntStrict(g, "Games"),
             Input::parseIntStrict(min, "Minutes"),
             Input::parseIntStrict(sh, "Shots"),
             Input::parseIntStrict(ga, "GoalsAgainst"),
             Input::parseIntStrict(so, "Shutouts"));
    return in;
}
