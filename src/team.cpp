#include "team.h"
#include "algorithms.cpp"
#include "deque.cpp"
#include "stack.cpp"
#include "undo.cpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <type_traits>
#include <vector>

static bool matchTextValue(const std::string& lhs, Op op, const std::string& rhs)
{
    switch (op)
    {
        case Op::Equal:
            return lhs == rhs;
        case Op::NotEqual:
            return lhs != rhs;
        case Op::Less:
            return lhs < rhs;
        case Op::LessOrEqual:
            return lhs <= rhs;
        case Op::Greater:
            return lhs > rhs;
        case Op::GreaterOrEqual:
            return lhs >= rhs;
    }
    return false;
}

template <typename T>
static typename Deque<T>::Iterator findByNumberIter(Deque<T>& deq, int number)
{
    return Algorithms::findIf(deq.begin(), deq.end(), [number](const T& item)
    {
        return item.getNumber() == number;
    });
}

template <typename T>
static void appendDequeTextLines(std::ostream& out, const Deque<T>& deq)
{
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        out << it->toString() << '\n';
    }
}

template <typename T>
static void writeDequeToTextFile(const std::string& filePath,
                                 const std::string& headerComment,
                                 const Deque<T>& deq)
{
    File file(filePath);
    std::ofstream out = file.openWrite();
    out << "# " << headerComment << '\n';
    out << "# No   Surname      Name         BirthDate      Position           Height   Weight   Hand    Status      Active   ContractEnd\n";
    appendDequeTextLines(out, deq);
}

template <typename T>
static void writeTaggedDequeBinary(std::ostream& out, Position pos, const Deque<T>& deq)
{
    int posTag = static_cast<int>(pos);
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        binWritePod(out, posTag);
        it->writeBinary(out);
    }
}

template <typename T>
static void printDequeSection(std::ostream& out, const std::string& title, const Deque<T>& deq)
{
    out << "\n--- " << title << " (" << deq.size() << ") ---\n";
    if (deq.empty())
    {
        out << "(empty)\n";
        return;
    }
    out << Player::tableHeader() << '\n';
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        out << it->tableRow() << '\n';
    }
}

template <typename DefenderType>
static bool tryLoadDefenderSeason(Deque<DefenderType>& deq, int num, std::istringstream& ss)
{
    auto it = findByNumberIter(deq, num);
    if (it == deq.end())
    {
        return false;
    }
    std::string y, g, gl, a, pm, blk, pim;
    if (!(ss >> y >> g >> gl >> a >> pm >> blk >> pim))
    {
        throw InputException(21, "DefenderSeason", "Not enough fields for defender season");
    }
    it->addSeason(SkaterSeason(Input::parseIntStrict(y, "SeasonYear"),
                               Input::parseIntStrict(g, "Games"),
                               Input::parseIntStrict(gl, "Goals"),
                               Input::parseIntStrict(a, "Assists"),
                               Input::parseIntStrict(pim, "PenaltyMinutes")));
    it->setPlusMinus(it->getPlusMinus() + Input::parseIntStrict(pm, "PlusMinus"));
    it->setBlockedShots(it->getBlockedShots() + Input::parseIntStrict(blk, "BlockedShots"));
    return true;
}

template <typename ForwardType>
static bool tryLoadForwardSeason(Deque<ForwardType>& deq, int num, std::istringstream& ss)
{
    auto it = findByNumberIter(deq, num);
    if (it == deq.end())
    {
        return false;
    }
    std::string y, g, gl, a, pm, sog, gwg, fow, fot, pim;
    if (!(ss >> y >> g >> gl >> a >> pm >> sog >> gwg >> fow >> fot >> pim))
    {
        throw InputException(21, "ForwardSeason", "Not enough fields for forward season");
    }
    it->addSeason(SkaterSeason(Input::parseIntStrict(y, "SeasonYear"),
                               Input::parseIntStrict(g, "Games"),
                               Input::parseIntStrict(gl, "Goals"),
                               Input::parseIntStrict(a, "Assists"),
                               Input::parseIntStrict(pim, "PenaltyMinutes")));
    it->setShotsOnGoal(it->getShotsOnGoal() + Input::parseIntStrict(sog, "ShotsOnGoal"));
    it->setGameWinningGoals(it->getGameWinningGoals() + Input::parseIntStrict(gwg, "GameWinningGoals"));
    if constexpr (std::is_same_v<ForwardType, CenterForward>)
    {
        int won = it->getFaceoffsWon() + Input::parseIntStrict(fow, "FaceoffsWon");
        int tot = it->getFaceoffsTotal() + Input::parseIntStrict(fot, "FaceoffsTotal");
        it->setFaceoffs(won, tot);
    }
    return true;
}

static void writeGoalieSeasons(std::ostream& sout, const Deque<Goalie>& deq)
{
    for (Deque<Goalie>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        for (int i = 0; i < it->getSeasonsCount(); ++i)
        {
            sout << padLeft(std::to_string(it->getNumber()), 4) << "   "
                 << it->seasonToString(i) << '\n';
        }
    }
}

template <typename DefenderType>
static void writeDefenderSeasons(std::ostream& sout, const Deque<DefenderType>& deq)
{
    for (typename Deque<DefenderType>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        for (int i = 0; i < it->getSeasonsCount(); ++i)
        {
            const SkaterSeason& s = it->getSeason(i);
            int pm = (i == 0) ? it->getPlusMinus() : 0;
            int blk = (i == 0) ? it->getBlockedShots() : 0;
            sout << padLeft(std::to_string(it->getNumber()), 4) << "   "
                 << s.getYear() << "   " << s.getGames() << "   " << s.getGoals()
                 << "   " << s.getAssists() << "   " << pm << "   " << blk
                 << "   " << s.getPenaltyMinutes() << '\n';
        }
    }
}

template <typename ForwardType>
static void writeForwardSeasons(std::ostream& sout, const Deque<ForwardType>& deq)
{
    for (typename Deque<ForwardType>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        for (int i = 0; i < it->getSeasonsCount(); ++i)
        {
            const SkaterSeason& s = it->getSeason(i);
            int sog = (i == 0) ? it->getShotsOnGoal() : 0;
            int gwg = (i == 0) ? it->getGameWinningGoals() : 0;
            int fow = 0;
            int fot = 0;
            if constexpr (std::is_same_v<ForwardType, CenterForward>)
            {
                if (i == 0)
                {
                    fow = it->getFaceoffsWon();
                    fot = it->getFaceoffsTotal();
                }
            }
            sout << padLeft(std::to_string(it->getNumber()), 4) << "   "
                 << s.getYear() << "   " << s.getGames() << "   " << s.getGoals()
                 << "   " << s.getAssists() << "   0   " << sog << "   " << gwg
                 << "   " << fow << "   " << fot << "   " << s.getPenaltyMinutes() << '\n';
        }
    }
}

Team::Team() = default;

void Team::recordHistory(const std::string& entry)
{
    if (static_cast<int>(actionHistory.size()) >= MAX_HISTORY)
    {
        actionHistory.pop_front();
    }
    actionHistory.push_back(entry);
}

void Team::logExternalAction(const std::string& description)
{
    recordHistory(description);
}

Deque<Goalie>& Team::getGoalies() noexcept
{
    return goalies;
}

Deque<LeftDefender>& Team::getLeftDefenders() noexcept
{
    return leftDefenders;
}

Deque<RightDefender>& Team::getRightDefenders() noexcept
{
    return rightDefenders;
}

Deque<CenterForward>& Team::getCenterForwards() noexcept
{
    return centerForwards;
}

Deque<LeftForward>& Team::getLeftForwards() noexcept
{
    return leftForwards;
}

Deque<RightForward>& Team::getRightForwards() noexcept
{
    return rightForwards;
}

const Deque<Goalie>& Team::getGoalies() const noexcept
{
    return goalies;
}

const Deque<LeftDefender>& Team::getLeftDefenders() const noexcept
{
    return leftDefenders;
}

const Deque<RightDefender>& Team::getRightDefenders() const noexcept
{
    return rightDefenders;
}

const Deque<CenterForward>& Team::getCenterForwards() const noexcept
{
    return centerForwards;
}

const Deque<LeftForward>& Team::getLeftForwards() const noexcept
{
    return leftForwards;
}

const Deque<RightForward>& Team::getRightForwards() const noexcept
{
    return rightForwards;
}

Stack<UndoRecord<Goalie>>& Team::getGoalieUndo() noexcept
{
    return goalieUndo;
}

Stack<UndoRecord<LeftDefender>>& Team::getLeftDefenderUndo() noexcept
{
    return leftDefenderUndo;
}

Stack<UndoRecord<RightDefender>>& Team::getRightDefenderUndo() noexcept
{
    return rightDefenderUndo;
}

Stack<UndoRecord<CenterForward>>& Team::getCenterForwardUndo() noexcept
{
    return centerForwardUndo;
}

Stack<UndoRecord<LeftForward>>& Team::getLeftForwardUndo() noexcept
{
    return leftForwardUndo;
}

Stack<UndoRecord<RightForward>>& Team::getRightForwardUndo() noexcept
{
    return rightForwardUndo;
}

bool Team::hasNumber(int number) const noexcept
{
    return dequeHasNumber(goalies, number) ||
           dequeHasNumber(leftDefenders, number) ||
           dequeHasNumber(rightDefenders, number) ||
           dequeHasNumber(centerForwards, number) ||
           dequeHasNumber(leftForwards, number) ||
           dequeHasNumber(rightForwards, number);
}

int Team::size() const noexcept
{
    return goalies.size() + leftDefenders.size() + rightDefenders.size() +
           centerForwards.size() + leftForwards.size() + rightForwards.size();
}

void Team::clear() noexcept
{
    goalies.clear();
    leftDefenders.clear();
    rightDefenders.clear();
    centerForwards.clear();
    leftForwards.clear();
    rightForwards.clear();
    goalieUndo.clear();
    leftDefenderUndo.clear();
    rightDefenderUndo.clear();
    centerForwardUndo.clear();
    leftForwardUndo.clear();
    rightForwardUndo.clear();
    actionHistory.clear();
}

const std::deque<std::string>& Team::getActionHistory() const noexcept
{
    return actionHistory;
}

void Team::printHistory(std::ostream& out) const
{
    out << "\n=== Action History (last " << actionHistory.size() << " entries) ===\n";
    if (actionHistory.empty())
    {
        out << "History is empty.\n";
        return;
    }
    int idx = 1;
    for (const std::string& entry : actionHistory)
    {
        out << " " << idx++ << ". " << entry << '\n';
    }
}

std::string Team::promptReportFileName(const char* defaultFile)
{
    std::cout << "File name (Enter -> " << defaultFile << "): ";
    std::string fileName;
    if (!std::getline(std::cin, fileName) || Input::trim(fileName).empty())
    {
        return defaultFile;
    }
    return Input::trim(fileName);
}

enum class FieldInputKind
{
    Int,
    Double,
    Date,
    Text,
    Position,
    Hand,
    Status,
    Bool
};

struct FieldInputSpec
{
    Field field;
    FieldInputKind kind;
    const char* prompt;
    int minInt;
    int maxInt;
    double minDouble;
    double maxDouble;
    std::size_t maxLen;
};

static const FieldInputSpec FIELD_SPECS[FIELD_COUNT] =
{
    {Field::Number,         FieldInputKind::Int,      "Enter jersey number (1-99): ",          1,      99,     0.0,     0.0,     0},
    {Field::Surname,        FieldInputKind::Text,     "Enter Surname: ",                       0,      0,      0.0,     0.0,     40},
    {Field::Name,           FieldInputKind::Text,     "Enter Name: ",                          0,      0,      0.0,     0.0,     40},
    {Field::BirthDate,      FieldInputKind::Date,     "Enter BirthDate (dd.mm.yyyy): ",        0,      0,      0.0,     0.0,     20},
    {Field::Age,            FieldInputKind::Int,      "Enter age (1-100): ",                   1,      100,    0.0,     0.0,     0},
    {Field::Position,       FieldInputKind::Position, "Position (1-Goalie, 2-LD, 3-RD, 4-C, 5-LW, 6-RW): ", 1, 6, 0.0, 0.0, 0},
    {Field::Height,         FieldInputKind::Int,      "Enter height, cm (100-250): ",          100,    250,    0.0,     0.0,     0},
    {Field::Weight,         FieldInputKind::Int,      "Enter weight, kg (40-200): ",           40,     200,    0.0,     0.0,     0},
    {Field::Hand,           FieldInputKind::Hand,     "Hand (1-Left, 2-Right): ",              1,      2,      0.0,     0.0,     0},
    {Field::Status,         FieldInputKind::Status,   "Status (1-Ready, 2-Injured, 3-Suspended): ", 1, 3,      0.0,     0.0,     0},
    {Field::Active,         FieldInputKind::Bool,     "Active in roster? (yes/no): ",          0,      0,      0.0,     0.0,     0},
    {Field::ContractEnd,    FieldInputKind::Date,     "Enter ContractEnd (dd.mm.yyyy): ",      0,      0,      0.0,     0.0,     20},
    {Field::ContractDays,   FieldInputKind::Int,      "Enter contract days (-36500..36500): ", -36500, 36500,  0.0,     0.0,     0},
    {Field::Games,          FieldInputKind::Int,      "Enter Games (0-100000): ",              0,      100000, 0.0,     0.0,     0},
    {Field::PenaltyMinutes, FieldInputKind::Int,      "Enter PenaltyMinutes (0-100000): ",     0,      100000, 0.0,     0.0,     0},
    {Field::Goals,          FieldInputKind::Int,      "Enter Goals (0-100000): ",              0,      100000, 0.0,     0.0,     0},
    {Field::Assists,        FieldInputKind::Int,      "Enter Assists (0-100000): ",            0,      100000, 0.0,     0.0,     0},
    {Field::Points,         FieldInputKind::Int,      "Enter Points (0-100000): ",             0,      100000, 0.0,     0.0,     0},
    {Field::Rating,         FieldInputKind::Double,   "Enter Rating (-1000..10000): ",         0,      0,      -1000.0, 10000.0, 0},
    {Field::Gaa,            FieldInputKind::Double,   "Enter Gaa (-1000..10000): ",            0,      0,      -1000.0, 10000.0, 0},
    {Field::SavePercent,    FieldInputKind::Double,   "Enter SavePercent (-1000..10000): ",    0,      0,      -1000.0, 10000.0, 0},
    {Field::Shutouts,       FieldInputKind::Int,      "Enter Shutouts (0-100000): ",           0,      100000, 0.0,     0.0,     0}
};

static std::string readDate(const std::string& prompt, const std::string& name)
{
    std::string raw;
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, raw))
        {
            throw InputException(9, name, "Unexpected end of input stream");
        }
        try
        {
            return Date::fromString(Input::trim(raw)).toString();
        }
        catch (const InputException& ex)
        {
            std::cout << ex << '\n';
        }
    }
}

std::string Team::readFieldValue(Field field)
{
    std::string name = fieldName(field);
    std::string result;
    const FieldInputSpec& spec = FIELD_SPECS[static_cast<int>(field) - 1];

    switch (spec.kind)
    {
        case FieldInputKind::Int:
            result = std::to_string(Input::readInt(spec.prompt, name, spec.minInt, spec.maxInt));
            break;
        case FieldInputKind::Double:
        {
            double val = Input::readDouble(spec.prompt, name, spec.minDouble, spec.maxDouble);
            std::ostringstream ss;
            ss << val;
            result = ss.str();
            break;
        }
        case FieldInputKind::Date:
            result = readDate(spec.prompt, name);
            break;
        case FieldInputKind::Text:
            result = Input::readString(spec.prompt, name, spec.maxLen);
            break;
        case FieldInputKind::Position:
        {
            int choice = Input::readInt(spec.prompt, name, 1, 6);
            result = positionToString(static_cast<Position>(choice));
            break;
        }
        case FieldInputKind::Hand:
        {
            int choice = Input::readInt(spec.prompt, name, 1, 2);
            result = handToString(static_cast<Hand>(choice - 1));
            break;
        }
        case FieldInputKind::Status:
        {
            int choice = Input::readInt(spec.prompt, name, 1, 3);
            result = statusToString(static_cast<Status>(choice - 1));
            break;
        }
        case FieldInputKind::Bool:
            result = Input::readBool(spec.prompt) ? "Yes" : "No";
            break;
    }
    return result;
}

bool Team::matches(const Player& player, Field field, Op op, const std::string& value)
{
    if (!player.hasField(field))
    {
        return false;
    }
    if (isNumericField(field))
    {
        double lhs = player.fieldNumber(field);
        double rhs = Input::parseDoubleStrict(value, fieldName(field));
        switch (op)
        {
            case Op::Equal:
                return std::abs(lhs - rhs) < 1e-6;
            case Op::NotEqual:
                return std::abs(lhs - rhs) >= 1e-6;
            case Op::Less:
                return lhs < rhs;
            case Op::LessOrEqual:
                return lhs <= rhs;
            case Op::Greater:
                return lhs > rhs;
            case Op::GreaterOrEqual:
                return lhs >= rhs;
        }
    }
    if (isDateField(field))
    {
        Date lhs = Date::fromString(player.fieldText(field));
        Date rhs = Date::fromString(value);
        switch (op)
        {
            case Op::Equal:
                return lhs == rhs;
            case Op::NotEqual:
                return lhs != rhs;
            case Op::Less:
                return lhs < rhs;
            case Op::LessOrEqual:
                return lhs <= rhs;
            case Op::Greater:
                return lhs > rhs;
            case Op::GreaterOrEqual:
                return lhs >= rhs;
        }
    }
    std::string rhs = Input::trim(value);
    if (field == Field::Position)
    {
        if (op == Op::Equal || op == Op::NotEqual)
        {
            Position targetPos = positionFromString(rhs);
            return (op == Op::Equal) ? (player.getPosition() == targetPos) : (player.getPosition() != targetPos);
        }
        return matchTextValue(positionToString(player.getPosition()), op, rhs);
    }
    if (field == Field::Hand)
    {
        if (op == Op::Equal || op == Op::NotEqual)
        {
            Hand targetHand = handFromString(rhs);
            return (op == Op::Equal) ? (player.getHand() == targetHand) : (player.getHand() != targetHand);
        }
        return matchTextValue(handToString(player.getHand()), op, rhs);
    }
    if (field == Field::Status)
    {
        if (op == Op::Equal || op == Op::NotEqual)
        {
            Status targetStatus = statusFromString(rhs);
            return (op == Op::Equal) ? (player.getStatus() == targetStatus) : (player.getStatus() != targetStatus);
        }
        return matchTextValue(statusToString(player.getStatus()), op, rhs);
    }
    if (field == Field::Active)
    {
        if (op == Op::Equal || op == Op::NotEqual)
        {
            bool targetActive = parseBoolToken(rhs);
            return (op == Op::Equal) ? (player.isActive() == targetActive) : (player.isActive() != targetActive);
        }
        return matchTextValue(player.isActive() ? "Yes" : "No", op, rhs);
    }
    std::string lhs = player.fieldText(field);
    return matchTextValue(lhs, op, rhs);
}

bool Team::comesBefore(const Player& a, const Player& b, Field field, bool ascending)
{
    if (isNumericField(field))
    {
        double av = a.fieldNumber(field);
        double bv = b.fieldNumber(field);
        if (std::abs(av - bv) < 1e-9)
        {
            return a.getNumber() < b.getNumber();
        }
        return ascending ? (av < bv) : (av > bv);
    }
    if (isDateField(field))
    {
        Date ad = Date::fromString(a.fieldText(field));
        Date bd = Date::fromString(b.fieldText(field));
        if (ad == bd)
        {
            return a.getNumber() < b.getNumber();
        }
        return ascending ? (ad < bd) : (ad > bd);
    }
    std::string at = a.fieldText(field);
    std::string bt = b.fieldText(field);
    if (at == bt)
    {
        return a.getNumber() < b.getNumber();
    }
    return ascending ? (at < bt) : (at > bt);
}

void Team::print(std::ostream& out) const
{
    printDequeSection(out, "Goalies", goalies);
    printDequeSection(out, "Left Defenders", leftDefenders);
    printDequeSection(out, "Right Defenders", rightDefenders);
    printDequeSection(out, "Center Forwards", centerForwards);
    printDequeSection(out, "Left Forwards", leftForwards);
    printDequeSection(out, "Right Forwards", rightForwards);
    out << "\n     TOTAL: " << size() << '\n';
}

void Team::loadPlayersFileInto(Team& target, const std::string& playersPath)
{
    File playersFile(playersPath);
    std::ifstream inPlayers = playersFile.openRead();

    int lineNo = 0;
    std::string line;
    while (std::getline(inPlayers, line))
    {
        ++lineNo;
        std::string clean = Input::trim(line);
        if (clean.empty() || clean[0] == '#')
        {
            continue;
        }
        try
        {
            std::vector<std::string> cols = Input::splitColumns(clean);
            if (cols.size() < 11)
            {
                throw InputException(27, "PlayerLine", "Not enough columns in player line");
            }
            Position pos = positionFromString(cols[4]);
            std::istringstream ss(clean);
            switch (pos)
            {
                case Position::Goalie:
                {
                    Goalie item;
                    ss >> item;
                    target.addToRole(target.goalies, target.goalieUndo, item, false);
                    break;
                }
                case Position::LeftDefender:
                {
                    LeftDefender item;
                    ss >> item;
                    target.addToRole(target.leftDefenders, target.leftDefenderUndo, item, false);
                    break;
                }
                case Position::RightDefender:
                {
                    RightDefender item;
                    ss >> item;
                    target.addToRole(target.rightDefenders, target.rightDefenderUndo, item, false);
                    break;
                }
                case Position::CenterForward:
                {
                    CenterForward item;
                    ss >> item;
                    target.addToRole(target.centerForwards, target.centerForwardUndo, item, false);
                    break;
                }
                case Position::LeftForward:
                {
                    LeftForward item;
                    ss >> item;
                    target.addToRole(target.leftForwards, target.leftForwardUndo, item, false);
                    break;
                }
                case Position::RightForward:
                {
                    RightForward item;
                    ss >> item;
                    target.addToRole(target.rightForwards, target.rightForwardUndo, item, false);
                    break;
                }
            }
        }
        catch (const AppException& ex)
        {
            throw FileException(103, playersPath, lineNo, ex.what());
        }
    }
}

void Team::loadSeasonsInto(Team& target, const std::string& seasonsPath, bool ignoreUnknownPlayers)
{
    if (seasonsPath.empty())
    {
        return;
    }
    File seasonsFile(seasonsPath);
    std::ifstream inSeasons = seasonsFile.openRead();
    int sLineNo = 0;
    std::string sLine;
    while (std::getline(inSeasons, sLine))
    {
        ++sLineNo;
        std::string clean = Input::trim(sLine);
        if (clean.empty() || clean[0] == '#')
        {
            continue;
        }
        try
        {
            std::istringstream ss(clean);
            std::string numTok;
            if (!(ss >> numTok))
            {
                continue;
            }
            int num = Input::parseIntStrict(numTok, "Number");
            auto gIt = findByNumberIter(target.goalies, num);
            if (gIt != target.goalies.end())
            {
                GoalieSeason gs;
                ss >> gs;
                gIt->addSeason(gs);
                continue;
            }
            bool matched = tryLoadDefenderSeason(target.leftDefenders, num, ss) ||
                           tryLoadDefenderSeason(target.rightDefenders, num, ss) ||
                           tryLoadForwardSeason(target.centerForwards, num, ss) ||
                           tryLoadForwardSeason(target.leftForwards, num, ss) ||
                           tryLoadForwardSeason(target.rightForwards, num, ss);
            if (!matched && !ignoreUnknownPlayers)
            {
                throw FileException(112, seasonsPath, sLineNo,
                                    "Season references a non-existent player number");
            }
        }
        catch (const AppException& ex)
        {
            throw FileException(103, seasonsPath, sLineNo, ex.what());
        }
    }
}

void Team::loadFromFile(const std::string& playersPath, const std::string& seasonsPath, bool ignoreUnknownSeasons)
{
    Team loaded;
    loadPlayersFileInto(loaded, playersPath);
    loadSeasonsInto(loaded, seasonsPath, ignoreUnknownSeasons);
    *this = std::move(loaded);
    recordHistory("Loaded file " + playersPath + " (" + std::to_string(size()) + " players)");
}

void Team::loadAllRoleFiles(const std::string& dataDir, const std::string& seasonsPath)
{
    namespace fs = std::filesystem;
    if (!fs::exists(dataDir) || !fs::is_directory(dataDir))
    {
        throw FileException(102, dataDir, 0, "Data directory not found");
    }

    std::vector<std::string> files;
    for (const fs::directory_entry& entry : fs::directory_iterator(dataDir))
    {
        if (!entry.is_regular_file())
        {
            continue;
        }
        std::string name = entry.path().filename().string();
        if (name.rfind("players_", 0) == 0 && entry.path().extension() == ".txt")
        {
            files.push_back(entry.path().string());
        }
    }
    if (files.empty())
    {
        throw FileException(102, dataDir, 0, "No players_*.txt files found in directory");
    }
    std::sort(files.begin(), files.end());

    Team loaded;
    for (const std::string& path : files)
    {
        loadPlayersFileInto(loaded, path);
    }
    loadSeasonsInto(loaded, seasonsPath, true);
    *this = std::move(loaded);
    recordHistory("Loaded " + std::to_string(files.size()) + " players_*.txt files (" +
                  std::to_string(size()) + " players)");
}

void Team::saveToFile(const std::string& playersPath, const std::string& seasonsPath) const
{
    {
        File playersFile(playersPath);
        std::ofstream out = playersFile.openWrite();
        out << "# Combined Team Roster\n";
        out << "# No   Surname      Name         BirthDate      Position           Height   Weight   Hand    Status      Active   ContractEnd\n";
        appendDequeTextLines(out, goalies);
        appendDequeTextLines(out, leftDefenders);
        appendDequeTextLines(out, rightDefenders);
        appendDequeTextLines(out, centerForwards);
        appendDequeTextLines(out, leftForwards);
        appendDequeTextLines(out, rightForwards);
    }

    std::string prefix = dirPrefixFromPath(playersPath);
    writeDequeToTextFile(prefix + positionFileName(Position::Goalie), "Roster: Goalie", goalies);
    writeDequeToTextFile(prefix + positionFileName(Position::LeftDefender), "Roster: LeftDefender", leftDefenders);
    writeDequeToTextFile(prefix + positionFileName(Position::RightDefender), "Roster: RightDefender", rightDefenders);
    writeDequeToTextFile(prefix + positionFileName(Position::CenterForward), "Roster: CenterForward", centerForwards);
    writeDequeToTextFile(prefix + positionFileName(Position::LeftForward), "Roster: LeftForward", leftForwards);
    writeDequeToTextFile(prefix + positionFileName(Position::RightForward), "Roster: RightForward", rightForwards);

    if (!seasonsPath.empty())
    {
        File seasonsFile(seasonsPath);
        std::ofstream sout = seasonsFile.openWrite();
        sout << "# Seasonal player statistics\n";
        writeGoalieSeasons(sout, goalies);
        writeDefenderSeasons(sout, leftDefenders);
        writeDefenderSeasons(sout, rightDefenders);
        writeForwardSeasons(sout, centerForwards);
        writeForwardSeasons(sout, leftForwards);
        writeForwardSeasons(sout, rightForwards);
    }
    const_cast<Team*>(this)->recordHistory("Saved text files (" + std::to_string(size()) + " players)");
}

void Team::saveToBinary(const std::string& binaryPath) const
{
    File binaryFile(binaryPath);
    std::ofstream out = binaryFile.openWrite(std::ios::out | std::ios::binary | std::ios::trunc);
    const char magic[4] = {'H', 'C', 'K', 'Y'};
    std::uint32_t version = 1;
    std::uint32_t total = static_cast<std::uint32_t>(size());

    out.write(magic, 4);
    binWritePod(out, version);
    binWritePod(out, total);
    writeTaggedDequeBinary(out, Position::Goalie, goalies);
    writeTaggedDequeBinary(out, Position::LeftDefender, leftDefenders);
    writeTaggedDequeBinary(out, Position::RightDefender, rightDefenders);
    writeTaggedDequeBinary(out, Position::CenterForward, centerForwards);
    writeTaggedDequeBinary(out, Position::LeftForward, leftForwards);
    writeTaggedDequeBinary(out, Position::RightForward, rightForwards);
    const_cast<Team*>(this)->recordHistory("Saved binary file (" + std::to_string(total) + " players)");
}

void Team::loadFromBinary(const std::string& binaryPath)
{
    File binaryFile(binaryPath);
    std::ifstream in = binaryFile.openRead(std::ios::in | std::ios::binary);
    char magic[4] = {0, 0, 0, 0};
    std::uint32_t version = 0;
    std::uint32_t total = 0;
    in.read(magic, 4);
    binReadPod(in, version);
    binReadPod(in, total);
    if (magic[0] != 'H' || magic[1] != 'C' || magic[2] != 'K' || magic[3] != 'Y' || version != 1)
    {
        throw FileException(107, binaryPath, 0, "Invalid binary team file header");
    }

    Team loaded;
    for (std::uint32_t i = 0; i < total; ++i)
    {
        int posTag = 0;
        binReadPod(in, posTag);
        Position pos = static_cast<Position>(posTag);
        switch (pos)
        {
            case Position::Goalie:
            {
                Goalie item;
                item.readBinary(in);
                loaded.addToRole(loaded.goalies, loaded.goalieUndo, item, false);
                break;
            }
            case Position::LeftDefender:
            {
                LeftDefender item;
                item.readBinary(in);
                loaded.addToRole(loaded.leftDefenders, loaded.leftDefenderUndo, item, false);
                break;
            }
            case Position::RightDefender:
            {
                RightDefender item;
                item.readBinary(in);
                loaded.addToRole(loaded.rightDefenders, loaded.rightDefenderUndo, item, false);
                break;
            }
            case Position::CenterForward:
            {
                CenterForward item;
                item.readBinary(in);
                loaded.addToRole(loaded.centerForwards, loaded.centerForwardUndo, item, false);
                break;
            }
            case Position::LeftForward:
            {
                LeftForward item;
                item.readBinary(in);
                loaded.addToRole(loaded.leftForwards, loaded.leftForwardUndo, item, false);
                break;
            }
            case Position::RightForward:
            {
                RightForward item;
                item.readBinary(in);
                loaded.addToRole(loaded.rightForwards, loaded.rightForwardUndo, item, false);
                break;
            }
            default:
                throw FileException(108, binaryPath, 0, "Unknown position tag in binary team file");
        }
    }
    *this = std::move(loaded);
    recordHistory("Loaded binary file (" + std::to_string(size()) + " players)");
}

std::ostream& operator<<(std::ostream& out, const Team& team)
{
    team.print(out);
    return out;
}

template <typename T>
void Team::saveReportToFile(const Deque<T>& deq, const std::string& header, const char* defaultFile)
{
    std::string fileName = promptReportFileName(defaultFile);
    File file(fileName);
    std::ofstream out = file.openWrite();
    out << "=== " << header << " | saved " << Date::today().toString() << " ===\n";
    printRole(deq, out);
    std::cout << "Result saved to " << fileName << '\n';
}

template <typename T>
bool Team::dequeHasNumber(const Deque<T>& deq, int number) noexcept
{
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        if (it->getNumber() == number)
        {
            return true;
        }
    }
    return false;
}

template <typename T>
Deque<T> Team::findStepInDeque(const Deque<T>& deq, const std::string& roleTitle, const std::string& criteria)
{
    std::cout << "\nAvailable search fields:\n";
    for (int i = 1; i <= FIELD_COUNT; ++i)
    {
        std::cout << " " << std::setw(2) << i << ". " << fieldName(static_cast<Field>(i)) << '\n';
    }
    int fieldChoice = Input::readInt("Select field (1-" + std::to_string(FIELD_COUNT) + "): ",
                                     "SearchField", 1, FIELD_COUNT);
    Field field = static_cast<Field>(fieldChoice);

    std::cout << "\nComparison operators:\n"
              << " 1. = (equal)\n"
              << " 2. != (not equal)\n"
              << " 3. < (less)\n"
              << " 4. <= (less or equal)\n"
              << " 5. > (greater)\n"
              << " 6. >= (greater or equal)\n";
    int opChoice = Input::readInt("Select operator (1-6): ", "ComparisonOp", 1, 6);
    Op op = static_cast<Op>(opChoice);

    std::string val = readFieldValue(field);
    std::string currentCrit = fieldName(field) + " " + opName(op) + " " + val;
    std::string fullCrit = criteria.empty() ? currentCrit : (criteria + "; " + currentCrit);

    Deque<T> result;
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        if (matches(*it, field, op, val))
        {
            result.pushBack(*it);
        }
    }

    std::cout << "\nSearch (" << roleTitle << "). Criteria: " << fullCrit << '\n';
    printRole(result, std::cout);

    if (result.empty())
    {
        return result;
    }
    if (Input::readBool("Refine selection with another condition? (yes/no): "))
    {
        return findStepInDeque(result, roleTitle, fullCrit);
    }
    if (Input::readBool("Save result to file? (yes/no): "))
    {
        saveReportToFile(result, "Search (" + roleTitle + "). Criteria: " + fullCrit, DEFAULT_SEARCH_FILE);
    }
    return result;
}

template <typename T>
void Team::printRole(const Deque<T>& deq, std::ostream& out)
{
    out << Player::tableHeader() << '\n';
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        out << it->tableRow() << '\n';
    }
    out << "\n     TOTAL: " << deq.size() << '\n';
}

template <typename T>
void Team::addToRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack, const T& player, bool trackUndo)
{
    if (hasNumber(player.getNumber()))
    {
        std::string msg = "Player with number " + std::to_string(player.getNumber()) + " already exists";
        throw InputException(28, "Number", msg);
    }
    deq.pushBack(player);
    if (trackUndo)
    {
        std::string desc = "Added player #" + std::to_string(player.getNumber()) +
                           " " + player.getSurname() + " " + player.getName();
        undoStack.push(UndoRecord<T>::makeAdd(player.getNumber(), "Undid: " + desc));
        recordHistory(desc);
    }
}

template <typename T>
void Team::removeFromRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack, int number)
{
    auto it = Algorithms::findIf(deq.begin(), deq.end(), [number](const T& item)
    {
        return item.getNumber() == number;
    });
    if (it == deq.end())
    {
        throw ContainerException(211, number, "Player with this number not found in this role");
    }
    T snapshot = *it;
    deq.erase(it);
    std::string desc = "Removed player #" + std::to_string(snapshot.getNumber()) +
                       " " + snapshot.getSurname() + " " + snapshot.getName();
    undoStack.push(UndoRecord<T>::makeRemove(snapshot, "Undid: " + desc));
    recordHistory(desc);
}

template <typename T>
void Team::editInRole(Deque<T>& deq,
                      Stack<UndoRecord<T>>& undoStack,
                      const std::string& playersPath,
                      const std::string& seasonsPath)
{
    int number = Input::readInt("Enter player number to edit (1-99): ", "Number", 1, 99);
    auto it = Algorithms::findIf(deq.begin(), deq.end(), [number](const T& item)
    {
        return item.getNumber() == number;
    });
    if (it == deq.end())
    {
        throw ContainerException(211, number, "Player with this number not found in this role");
    }

    std::cout << "\nCurrent data:\n" << Player::tableHeader() << '\n' << it->tableRow() << '\n';
    std::cout << "\nEditable fields:\n";
    for (int i = 1; i <= FIELD_COUNT; ++i)
    {
        Field f = static_cast<Field>(i);
        if (isEditableField(f))
        {
            std::cout << " " << std::setw(2) << i << ". " << fieldName(f)
                      << " (current: " << it->fieldText(f) << ")\n";
        }
    }
    Field field = Field::Number;
    while (true)
    {
        int choice = Input::readInt("Select field number to edit: ", "Field", 1, FIELD_COUNT);
        field = static_cast<Field>(choice);
        if (isEditableField(field))
        {
            break;
        }
        std::cout << "[Error #25] Field " << fieldName(field) << " is computed automatically.\n";
    }

    T backup = *it;
    while (true)
    {
        std::string newValue = readFieldValue(field);
        try
        {
            if (field == Field::Number)
            {
                int newNum = Input::parseIntStrict(newValue, "Number");
                if (newNum != it->getNumber() && hasNumber(newNum))
                {
                    throw InputException(28, "Number", "Another player with this number already exists");
                }
            }
            it->setField(field, newValue);
            break;
        }
        catch (const InputException& ex)
        {
            std::cout << ex << '\n';
        }
    }

    std::string desc = "Edited #" + std::to_string(it->getNumber()) +
                       " (" + fieldName(field) + ")";
    undoStack.push(UndoRecord<T>::makeEdit(it->getNumber(), backup, "Undid: " + desc));
    recordHistory(desc);

    std::cout << "Updated.\n";
    if (!playersPath.empty() && Input::readBool("Save changes to team files? (yes/no): "))
    {
        saveToFile(playersPath, seasonsPath);
    }
}

template <typename T>
void Team::addSeasonInRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack)
{
    int number = Input::readInt("Enter player number (1-99): ", "Number", 1, 99);
    auto it = Algorithms::findIf(deq.begin(), deq.end(), [number](const T& item)
    {
        return item.getNumber() == number;
    });
    if (it == deq.end())
    {
        throw ContainerException(211, number, "Player with this number not found in this role");
    }

    T backup = *it;
    int year = Input::readInt("Season start year (1950-2100): ", "SeasonYear", 1950, 2100);
    int g = Input::readInt("Games played (0-200): ", "Games", 0, 200);
    if constexpr (std::is_same_v<T, Goalie>)
    {
        int min = Input::readInt("Minutes played: ", "Minutes", 0, 20000);
        int sh = Input::readInt("Shots faced: ", "Shots", 0, 20000);
        int ga = Input::readInt("Goals against: ", "GoalsAgainst", 0, 20000);
        int so = Input::readInt("Shutouts: ", "Shutouts", 0, g);
        *it += GoalieSeason(year, g, min, sh, ga, so);
    }
    else
    {
        int gl = Input::readInt("Goals: ", "Goals", 0, 200);
        int a = Input::readInt("Assists: ", "Assists", 0, 200);
        int pim = Input::readInt("Penalty minutes: ", "PenaltyMinutes", 0, 500);
        *it += SkaterSeason(year, g, gl, a, pim);
    }

    std::string desc = "Added season to player #" + std::to_string(number);
    undoStack.push(UndoRecord<T>::makeEdit(number, backup, "Undid: " + desc));
    recordHistory(desc);
}

template <typename T>
void Team::removeSeasonInRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack)
{
    int number = Input::readInt("Enter player number (1-99): ", "Number", 1, 99);
    auto it = Algorithms::findIf(deq.begin(), deq.end(), [number](const T& item)
    {
        return item.getNumber() == number;
    });
    if (it == deq.end())
    {
        throw ContainerException(211, number, "Player with this number not found in this role");
    }
    int count = it->getSeasonsCount();
    if (count == 0)
    {
        throw ContainerException(209, 0, "Player has no seasons to remove");
    }

    std::cout << "\nPlayer #" << number << " seasons:\n";
    for (int i = 0; i < count; ++i)
    {
        std::cout << " " << (i + 1) << ". " << it->seasonToString(i) << '\n';
    }
    int idx = Input::readInt("Select season to remove (1-" + std::to_string(count) + "): ",
                             "SeasonIndex", 1, count);

    T backup = *it;
    int removedYear = it->seasonYear(idx - 1);
    it->removeSeason(idx - 1);

    std::string desc = "Removed season " + std::to_string(removedYear) +
                       " from player #" + std::to_string(number);
    undoStack.push(UndoRecord<T>::makeEdit(number, backup, "Undid: " + desc));
    recordHistory(desc);
}

template <typename T>
Deque<T> Team::findInRole(const Deque<T>& deq, const std::string& roleTitle)
{
    return findStepInDeque(deq, roleTitle, "");
}

template <typename T>
Deque<T> Team::sortRole(const Deque<T>& deq, const std::string& roleTitle)
{
    std::cout << "\nAvailable sort fields:\n";
    for (int i = 1; i <= FIELD_COUNT; ++i)
    {
        std::cout << " " << std::setw(2) << i << ". " << fieldName(static_cast<Field>(i)) << '\n';
    }
    int fieldChoice = Input::readInt("Select field (1-" + std::to_string(FIELD_COUNT) + "): ",
                                     "SortField", 1, FIELD_COUNT);
    Field field = static_cast<Field>(fieldChoice);
    bool ascending = Input::readBool("Sort ascending? (yes/no): ");

    std::vector<T> players;
    players.reserve(static_cast<std::size_t>(deq.size()));
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        players.push_back(*it);
    }

    Algorithms::sort(players.begin(), players.end(), [field, ascending](const T& a, const T& b)
    {
        return comesBefore(a, b, field, ascending);
    });

    Deque<T> result;
    for (const T& p : players)
    {
        result.pushBack(p);
    }

    std::cout << "\n=== Sort (" << roleTitle << "): " << fieldName(field)
              << (ascending ? " (ascending)" : " (descending)") << " ===\n";
    printRole(result, std::cout);

    recordHistory("Sorted " + roleTitle + " by " + fieldName(field));

    if (!result.empty() && Input::readBool("Save sorted list to file? (yes/no): "))
    {
        std::string header = "Sort (" + roleTitle + "): " + fieldName(field)
                             + (ascending ? " (ascending)" : " (descending)");
        saveReportToFile(result, header, DEFAULT_SORT_FILE);
    }
    return result;
}

template <typename T>
Deque<T> Team::findBestWorstInRole(const Deque<T>& deq, const std::string& roleTitle)
{
    Deque<T> result;
    if (deq.empty())
    {
        std::cout << "No players in " << roleTitle << ".\n";
        return result;
    }

    int mode = Input::readInt("Mode (1 - Best players, 2 - Worst players): ", "Mode", 1, 2);
    bool findBest = (mode == 1);

    std::vector<Field> available;
    const T& sample = deq.front();
    for (int i = 1; i <= FIELD_COUNT; ++i)
    {
        Field f = static_cast<Field>(i);
        if (isNumericField(f) && sample.hasField(f))
        {
            available.push_back(f);
        }
    }

    std::vector<Field> selected;
    while (true)
    {
        std::cout << "\nAvailable numeric metrics (" << roleTitle << "):\n";
        for (std::size_t i = 0; i < available.size(); ++i)
        {
            std::cout << " " << std::setw(2) << (i + 1) << ". " << fieldName(available[i]) << '\n';
        }
        int idx = Input::readInt("Select metric (1-" + std::to_string(available.size()) + "): ",
                                 "Metric", 1, static_cast<int>(available.size()));
        Field chosen = available[static_cast<std::size_t>(idx - 1)];
        if (std::find(selected.begin(), selected.end(), chosen) == selected.end())
        {
            selected.push_back(chosen);
        }
        if (selected.size() >= available.size() || !Input::readBool("Add another metric to combine? (yes/no): "))
        {
            break;
        }
    }

    int limit = Input::readInt("How many players to show (1-" + std::to_string(deq.size()) + "): ",
                               "Count", 1, deq.size());

    std::vector<T> players;
    players.reserve(static_cast<std::size_t>(deq.size()));
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        players.push_back(*it);
    }

    std::vector<double> mins(selected.size(), 0.0);
    std::vector<double> maxs(selected.size(), 0.0);
    for (std::size_t k = 0; k < selected.size(); ++k)
    {
        Field f = selected[k];
        auto bounds = std::minmax_element(players.begin(), players.end(), [f](const T& a, const T& b)
        {
            return a.fieldNumber(f) < b.fieldNumber(f);
        });
        mins[k] = bounds.first->fieldNumber(f);
        maxs[k] = bounds.second->fieldNumber(f);
    }

    auto computeScore = [&selected, &mins, &maxs](const T& p)
    {
        double total = 0.0;
        for (std::size_t k = 0; k < selected.size(); ++k)
        {
            Field f = selected[k];
            double val = p.fieldNumber(f);
            double span = maxs[k] - mins[k];
            double norm = (span < 1e-9) ? 1.0 : ((val - mins[k]) / span);
            if (f == Field::Gaa || f == Field::PenaltyMinutes)
            {
                norm = 1.0 - norm;
            }
            total += norm;
        }
        return total;
    };

    std::sort(players.begin(), players.end(), [&computeScore, findBest](const T& a, const T& b)
    {
        double sa = computeScore(a);
        double sb = computeScore(b);
        if (std::abs(sa - sb) < 1e-9)
        {
            return a.getNumber() < b.getNumber();
        }
        return findBest ? (sa > sb) : (sa < sb);
    });

    std::string metricsLabel;
    for (std::size_t k = 0; k < selected.size(); ++k)
    {
        if (k > 0)
        {
            metricsLabel += " + ";
        }
        metricsLabel += fieldName(selected[k]);
    }

    std::string header = std::string(findBest ? "Top-" : "Bottom-") + std::to_string(limit) +
                         " (" + roleTitle + ") by " + metricsLabel;
    std::cout << "\n=== " << header << " ===\n";
    for (int i = 0; i < limit; ++i)
    {
        const T& p = players[static_cast<std::size_t>(i)];
        result.pushBack(p);
        std::cout << " " << (i + 1) << ". #" << p.getNumber() << " "
                  << p.getSurname() << " " << p.getName();
        for (Field f : selected)
        {
            std::cout << " | " << fieldName(f) << ": " << p.fieldText(f);
        }
        std::cout << '\n';
    }

    recordHistory("Found " + header);
    if (Input::readBool("Save result to file? (yes/no): "))
    {
        saveReportToFile(result, header, DEFAULT_SEARCH_FILE);
    }
    return result;
}

template <typename T>
void Team::suggestReplacementInRole(const Deque<T>& deq, int number)
{
    auto targetIt = Algorithms::findIf(deq.cbegin(), deq.cend(), [number](const T& item)
    {
        return item.getNumber() == number;
    });
    if (targetIt == deq.cend())
    {
        std::cout << "Player with number " << number << " not found in this role.\n";
        return;
    }

    const T& target = *targetIt;
    double targetRating = target.rating();

    std::vector<T> candidates;
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        if (it->getNumber() != number &&
            it->getStatus() == Status::Ready &&
            it->isActive())
        {
            candidates.push_back(*it);
        }
    }

    if (candidates.empty())
    {
        std::cout << "No available replacement candidates found for position "
                  << positionToString(target.getPosition()) << ".\n";
        return;
    }

    Algorithms::sort(candidates.begin(), candidates.end(), [](const T& a, const T& b)
    {
        if (std::abs(a.rating() - b.rating()) < 1e-9)
        {
            return a.getNumber() < b.getNumber();
        }
        return a.rating() > b.rating();
    });

    std::cout << "\n=== Replacement candidates for #" << target.getNumber() << " "
              << target.getSurname() << " " << target.getName()
              << " (" << positionToString(target.getPosition())
              << ", rating: " << formatTwo(targetRating) << ") ===\n";

    std::size_t topLimit = candidates.size() < 3 ? candidates.size() : 3;
    for (std::size_t i = 0; i < topLimit; ++i)
    {
        const T& cand = candidates[i];
        double delta = cand.rating() - targetRating;
        std::cout << " " << (i + 1) << ". #" << cand.getNumber() << " "
                  << cand.getSurname() << " " << cand.getName()
                  << " | Status: " << statusToString(cand.getStatus())
                  << " | Rating: " << formatTwo(cand.rating())
                  << " | Delta: " << (delta >= 0.0 ? "+" : "") << formatTwo(delta) << '\n';
    }
}

template <typename T>
void Team::showRatingChangeInRole(Deque<T>& deq, int number)
{
    auto it = Algorithms::findIf(deq.begin(), deq.end(), [number](const T& item)
    {
        return item.getNumber() == number;
    });
    if (it == deq.end())
    {
        throw ContainerException(211, number, "Player with this number not found in this role");
    }
    it->ratingChange();
}

template <typename T>
void Team::undoRole(Deque<T>& deq, Stack<UndoRecord<T>>& undoStack)
{
    if (undoStack.empty())
    {
        throw ContainerException(212, -1, "Undo history is empty for this role");
    }
    UndoRecord<T> rec = undoStack.pop();
    rec.apply(deq);
    recordHistory(rec.getDescription());
}

#define INSTANTIATE_TEAM_ROLE(RoleType)                                                                      \
    template void Team::printRole<RoleType>(const Deque<RoleType>&, std::ostream&);                          \
    template void Team::addToRole<RoleType>(Deque<RoleType>&, Stack<UndoRecord<RoleType>>&, const RoleType&, bool); \
    template void Team::removeFromRole<RoleType>(Deque<RoleType>&, Stack<UndoRecord<RoleType>>&, int);       \
    template void Team::editInRole<RoleType>(Deque<RoleType>&, Stack<UndoRecord<RoleType>>&, const std::string&, const std::string&); \
    template void Team::addSeasonInRole<RoleType>(Deque<RoleType>&, Stack<UndoRecord<RoleType>>&);           \
    template void Team::removeSeasonInRole<RoleType>(Deque<RoleType>&, Stack<UndoRecord<RoleType>>&);        \
    template Deque<RoleType> Team::findInRole<RoleType>(const Deque<RoleType>&, const std::string&);         \
    template Deque<RoleType> Team::sortRole<RoleType>(const Deque<RoleType>&, const std::string&);           \
    template Deque<RoleType> Team::findBestWorstInRole<RoleType>(const Deque<RoleType>&, const std::string&); \
    template void Team::suggestReplacementInRole<RoleType>(const Deque<RoleType>&, int);                     \
    template void Team::showRatingChangeInRole<RoleType>(Deque<RoleType>&, int);                             \
    template void Team::undoRole<RoleType>(Deque<RoleType>&, Stack<UndoRecord<RoleType>>&);

INSTANTIATE_TEAM_ROLE(Goalie)
INSTANTIATE_TEAM_ROLE(LeftDefender)
INSTANTIATE_TEAM_ROLE(RightDefender)
INSTANTIATE_TEAM_ROLE(CenterForward)
INSTANTIATE_TEAM_ROLE(LeftForward)
INSTANTIATE_TEAM_ROLE(RightForward)

#undef INSTANTIATE_TEAM_ROLE
