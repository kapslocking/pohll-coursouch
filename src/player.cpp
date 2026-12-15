#include "player.h"
#include "file_manager.h"
#include "input.h"
#include <sstream>

Player::Player()
    : number(1),
      surname("Ivanov"),
      name("Ivan"),
      birthDate(1, 1, 2000),
      position(Position::LeftForward),
      height(180),
      weight(80),
      hand(Hand::Left),
      status(Status::Ready),
      active(true),
      contractEnd(30, 6, 2027),
      games(0),
      penaltyMinutes(0),
      seasonsCount(0)
{
}

Player::Player(int number, const std::string& surname, const std::string& name,
               const Date& birthDate, Position position, int height, int weight,
               Hand hand, Status status, bool active, const Date& contractEnd)
    : number(1),
      surname("Ivanov"),
      name("Ivan"),
      birthDate(1, 1, 2000),
      position(position),
      height(180),
      weight(80),
      hand(hand),
      status(status),
      active(active),
      contractEnd(contractEnd),
      games(0),
      penaltyMinutes(0),
      seasonsCount(0)
{
    setNumber(number);
    setSurname(surname);
    setName(name);
    setBirthDate(birthDate);
    setHeight(height);
    setWeight(weight);
}

Player::~Player() = default;

void Player::addToTotals(int seasonGames, int seasonPenaltyMinutes)
{
    games += seasonGames;
    penaltyMinutes += seasonPenaltyMinutes;
    ++seasonsCount;
}

void Player::subtractFromTotals(int seasonGames, int seasonPenaltyMinutes)
{
    games -= seasonGames;
    penaltyMinutes -= seasonPenaltyMinutes;
    --seasonsCount;
}

int Player::getNumber() const noexcept
{
    return number;
}

const std::string& Player::getSurname() const noexcept
{
    return surname;
}

const std::string& Player::getName() const noexcept
{
    return name;
}

const Date& Player::getBirthDate() const noexcept
{
    return birthDate;
}

Position Player::getPosition() const noexcept
{
    return position;
}

int Player::getHeight() const noexcept
{
    return height;
}

int Player::getWeight() const noexcept
{
    return weight;
}

Hand Player::getHand() const noexcept
{
    return hand;
}

Status Player::getStatus() const noexcept
{
    return status;
}

bool Player::isActive() const noexcept
{
    return active;
}

const Date& Player::getContractEnd() const noexcept
{
    return contractEnd;
}

int Player::getGames() const noexcept
{
    return games;
}

int Player::getPenaltyMinutes() const noexcept
{
    return penaltyMinutes;
}

int Player::getSeasonsCount() const noexcept
{
    return seasonsCount;
}

void Player::setNumber(int value)
{
    Input::checkRange(value, 1, 99, "Number");
    number = value;
}

void Player::setSurname(const std::string& value)
{
    Input::validateLettersText(value, "Surname", 40);
    surname = Input::trim(value);
}

void Player::setName(const std::string& value)
{
    Input::validateLettersText(value, "Name", 40);
    name = Input::trim(value);
}

void Player::setBirthDate(const Date& value)
{
    if (!value.isValid() || value > Date::today())
    {
        throw InputException(23, "BirthDate", "Invalid birth date or date in the future");
    }
    birthDate = value;
}

void Player::setHeight(int value)
{
    Input::checkRange(value, 100, 250, "Height");
    height = value;
}

void Player::setWeight(int value)
{
    Input::checkRange(value, 40, 200, "Weight");
    weight = value;
}

void Player::setHand(Hand value)
{
    hand = value;
}

void Player::setStatus(Status value)
{
    status = value;
}

void Player::setActive(bool value)
{
    active = value;
}

void Player::setContractEnd(const Date& value)
{
    if (!value.isValid())
    {
        throw InputException(24, "ContractEnd", "Invalid contract end date");
    }
    contractEnd = value;
}

void Player::setField(Field field, const std::string& value)
{
    switch (field)
    {
        case Field::Number:
            setNumber(Input::parseIntStrict(value, "Number"));
            return;
        case Field::Surname:
            setSurname(value);
            return;
        case Field::Name:
            setName(value);
            return;
        case Field::BirthDate:
            setBirthDate(Date::fromString(value));
            return;
        case Field::Height:
            setHeight(Input::parseIntStrict(value, "Height"));
            return;
        case Field::Weight:
            setWeight(Input::parseIntStrict(value, "Weight"));
            return;
        case Field::Hand:
            setHand(handFromString(value));
            return;
        case Field::Status:
            setStatus(statusFromString(value));
            return;
        case Field::Active:
            setActive(parseBoolToken(value));
            return;
        case Field::ContractEnd:
            setContractEnd(Date::fromString(value));
            return;
        default:
            throw InputException(25, fieldName(field).c_str(), "This field cannot be edited directly");
    }
}

int Player::age() const
{
    Date now = Date::today();
    int years = now.getYear() - birthDate.getYear();
    if (now.getMonth() < birthDate.getMonth() ||
        (now.getMonth() == birthDate.getMonth() && now.getDay() < birthDate.getDay()))
    {
        --years;
    }
    return years < 0 ? 0 : years;
}

int Player::daysToContractEnd() const
{
    return contractEnd.toDays() - Date::today().toDays();
}

bool Player::hasField(Field field) const
{
    switch (field)
    {
        case Field::Number:
        case Field::Surname:
        case Field::Name:
        case Field::BirthDate:
        case Field::Age:
        case Field::Position:
        case Field::Height:
        case Field::Weight:
        case Field::Hand:
        case Field::Status:
        case Field::Active:
        case Field::ContractEnd:
        case Field::ContractDays:
        case Field::Games:
        case Field::PenaltyMinutes:
        case Field::Rating:
            return true;
        default:
            return false;
    }
}

double Player::fieldNumber(Field field) const
{
    switch (field)
    {
        case Field::Number:
            return static_cast<double>(number);
        case Field::Age:
            return static_cast<double>(age());
        case Field::Height:
            return static_cast<double>(height);
        case Field::Weight:
            return static_cast<double>(weight);
        case Field::ContractDays:
            return static_cast<double>(daysToContractEnd());
        case Field::Games:
            return static_cast<double>(games);
        case Field::PenaltyMinutes:
            return static_cast<double>(penaltyMinutes);
        case Field::Rating:
            return rating();
        default:
            return 0.0;
    }
}

std::string Player::fieldText(Field field) const
{
    switch (field)
    {
        case Field::Number:
            return std::to_string(number);
        case Field::Surname:
            return surname;
        case Field::Name:
            return name;
        case Field::BirthDate:
            return birthDate.toString();
        case Field::Age:
            return std::to_string(age());
        case Field::Position:
            return positionToString(position);
        case Field::Height:
            return std::to_string(height);
        case Field::Weight:
            return std::to_string(weight);
        case Field::Hand:
            return handToString(hand);
        case Field::Status:
            return statusToString(status);
        case Field::Active:
            return active ? "Yes" : "No";
        case Field::ContractEnd:
            return contractEnd.toString();
        case Field::ContractDays:
            return std::to_string(daysToContractEnd());
        case Field::Games:
            return std::to_string(games);
        case Field::PenaltyMinutes:
            return std::to_string(penaltyMinutes);
        case Field::Rating:
            return formatTwo(rating());
        default:
            return "-";
    }
}

void Player::write(std::ostream& out) const
{
    out << toString();
}

void Player::read(std::istream& in)
{
    std::string line;
    if (!std::getline(in, line))
    {
        throw InputException(26, "Player", "Failed to read player line");
    }
    std::vector<std::string> cols = Input::splitColumns(line);
    if (cols.size() < 11)
    {
        throw InputException(27, "Player", "Expected at least 11 columns for player");
    }
    setNumber(Input::parseIntStrict(cols[0], "Number"));
    setSurname(cols[1]);
    setName(cols[2]);
    setBirthDate(Date::fromString(cols[3]));
    Position parsedPos = positionFromString(cols[4]);
    if (parsedPos != position)
    {
        throw InputException(16, "Position", "Position in line does not match selected player class");
    }
    setHeight(Input::parseIntStrict(cols[5], "Height"));
    setWeight(Input::parseIntStrict(cols[6], "Weight"));
    setHand(handFromString(cols[7]));
    setStatus(statusFromString(cols[8]));
    setActive(parseBoolToken(cols[9]));
    std::size_t contractIdx = (cols.size() >= 12 && cols[10].size() == 10 && cols[11].size() == 10) ? 11 : 10;
    setContractEnd(Date::fromString(cols[contractIdx]));
}

void Player::writeBinary(std::ostream& out) const
{
    int posVal = static_cast<int>(position);
    int handVal = static_cast<int>(hand);
    int statusVal = static_cast<int>(status);
    std::uint8_t activeByte = active ? 1 : 0;

    binWritePod(out, number);
    binWriteString(out, surname);
    binWriteString(out, name);
    birthDate.writeBinary(out);
    binWritePod(out, posVal);
    binWritePod(out, height);
    binWritePod(out, weight);
    binWritePod(out, handVal);
    binWritePod(out, statusVal);
    binWritePod(out, activeByte);
    contractEnd.writeBinary(out);
    binWritePod(out, games);
    binWritePod(out, penaltyMinutes);
}

void Player::readBinary(std::istream& in)
{
    int num = 0;
    std::string sur;
    std::string nm;
    Date bd;
    int posVal = 1;
    int h = 0;
    int w = 0;
    int handVal = 0;
    int statusVal = 0;
    std::uint8_t activeByte = 0;
    Date ce;
    int g = 0;
    int pim = 0;

    binReadPod(in, num);
    sur = binReadString(in);
    nm = binReadString(in);
    bd.readBinary(in);
    binReadPod(in, posVal);
    binReadPod(in, h);
    binReadPod(in, w);
    binReadPod(in, handVal);
    binReadPod(in, statusVal);
    binReadPod(in, activeByte);
    ce.readBinary(in);
    binReadPod(in, g);
    binReadPod(in, pim);

    setNumber(num);
    setSurname(sur);
    setName(nm);
    setBirthDate(bd);
    position = static_cast<Position>(posVal);
    setHeight(h);
    setWeight(w);
    setHand(static_cast<Hand>(handVal));
    setStatus(static_cast<Status>(statusVal));
    setActive(activeByte != 0);
    setContractEnd(ce);
    games = g;
    penaltyMinutes = pim;
    seasonsCount = 0;
}

int Player::askSeasonNumber(const std::string& prompt, int defaultValue) const
{
    std::cout << prompt << " (default " << defaultValue << "): ";
    std::string line;
    if (!std::getline(std::cin, line))
    {
        return defaultValue;
    }
    std::string clean = Input::trim(line);
    if (clean.empty())
    {
        return defaultValue;
    }
    int idx = Input::parseIntStrict(clean, "SeasonIndex");
    Input::checkRange(idx, 1, seasonsCount, "SeasonIndex");
    return idx - 1;
}

void Player::saveDynamics(int first, int second) const
{
    std::string fileName = "dinamika_" + translit(surname) + "_" + std::to_string(number) + ".txt";
    File file(fileName);
    std::ofstream out = file.openWrite(std::ios::out | std::ios::app);
    out << "=== #" << number << " " << surname << " " << name
        << " (" << positionToString(position) << ") | saved " << Date::today().toString() << " ===\n";
    out << dynamicsText(first, second) << '\n';
}

double Player::ratingChange()
{
    if (seasonsCount < 2)
    {
        throw ContainerException(209, seasonsCount, "At least 2 seasons are required to compute rating dynamics");
    }
    std::cout << "\nSeasons for player #" << number << " " << surname << " " << name << ":\n";
    for (int i = 0; i < seasonsCount; ++i)
    {
        std::cout << " " << (i + 1) << ". " << seasonLabel(seasonYear(i))
                  << " (rating: " << formatTwo(seasonRating(i)) << ")\n";
    }
    int first = askSeasonNumber("Enter first season index", 1);
    int second = askSeasonNumber("Enter second season index", seasonsCount);
    double diff = seasonRating(second) - seasonRating(first);

    std::cout << '\n' << dynamicsText(first, second) << '\n';
    if (Input::readBool("Save dynamics to file? (yes/no): "))
    {
        saveDynamics(first, second);
        std::cout << "Saved to dinamika_" << translit(surname) << "_" << number << ".txt\n";
    }
    return diff;
}

std::string Player::toString() const
{
    std::ostringstream ss;
    ss << padLeft(std::to_string(number), 4) << "   "
       << padRight(surname, 12) << "   "
       << padRight(name, 12) << "   "
       << padRight(birthDate.toString(), 12) << "   "
       << padRight(positionToString(position), 16) << "   "
       << padLeft(std::to_string(height), 4) << "   "
       << padLeft(std::to_string(weight), 3) << "   "
       << padRight(handToString(hand), 7) << "   "
       << padRight(statusToString(status), 11) << "   "
       << padRight(active ? "Yes" : "No", 5) << "   "
       << contractEnd.toString();
    return ss.str();
}

void Player::appendToFile(const std::string& playersPath, const std::string& seasonsPath) const
{
    {
        File playersFile(playersPath);
        std::ofstream out = playersFile.openWrite(std::ios::out | std::ios::app);
        out << toString() << '\n';
    }
    if (seasonsCount > 0)
    {
        File seasonsFile(seasonsPath);
        std::ofstream sout = seasonsFile.openWrite(std::ios::out | std::ios::app);
        for (int i = 0; i < seasonsCount; ++i)
        {
            sout << padLeft(std::to_string(number), 4) << "   " << seasonToString(i) << '\n';
        }
    }
}

static std::string fit(const std::string& text, std::size_t width)
{
    return text.size() <= width ? text : text.substr(0, width - 1) + ".";
}

std::string Player::tableHeader()
{
    std::ostringstream ss;
    ss << padLeft("No", 3) << "   "
       << padRight("Surname", 11) << "   "
       << padRight("Name", 10) << "   "
       << padRight("Position", 15) << "   "
       << padLeft("Age", 4) << "   "
       << padLeft("Hgt", 4) << "   "
       << padLeft("Wgt", 3) << "   "
       << padRight("Hand", 6) << "   "
       << padRight("Status", 11) << "   "
       << padRight("Active", 6) << "   "
       << padRight("ContractEnd", 11) << "   "
       << padLeft("GP", 4) << "   "
       << padLeft("PTS", 4) << "   "
       << padLeft("Rating", 7);
    return ss.str();
}

std::string Player::tableRow() const
{
    std::string ptsText = hasField(Field::Points) ? fieldText(Field::Points) : "-";
    std::ostringstream ss;
    ss << padLeft(std::to_string(number), 3) << "   "
       << padRight(fit(surname, 11), 11) << "   "
       << padRight(fit(name, 10), 10) << "   "
       << padRight(positionToString(position), 15) << "   "
       << padLeft(std::to_string(age()), 4) << "   "
       << padLeft(std::to_string(height), 4) << "   "
       << padLeft(std::to_string(weight), 3) << "   "
       << padRight(handToString(hand), 6) << "   "
       << padRight(statusToString(status), 11) << "   "
       << padRight(active ? "Yes" : "No", 6) << "   "
       << padRight(contractEnd.toString(), 11) << "   "
       << padLeft(std::to_string(games), 4) << "   "
       << padLeft(ptsText, 4) << "   "
       << padLeft(formatTwo(rating()), 7);
    return ss.str();
}

bool Player::operator==(const Player& other) const noexcept
{
    return number == other.number;
}

bool Player::operator!=(const Player& other) const noexcept
{
    return !(*this == other);
}

bool Player::operator<(const Player& other) const noexcept
{
    return number < other.number;
}

std::ostream& operator<<(std::ostream& out, const Player& player)
{
    player.write(out);
    return out;
}

std::istream& operator>>(std::istream& in, Player& player)
{
    player.read(in);
    return in;
}
