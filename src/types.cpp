#include "types.h"
#include "input.h"
#include <cctype>
#include <iomanip>
#include <sstream>

namespace
{
std::string toLowerAscii(std::string s)
{
    for (char& ch : s)
    {
        if (ch >= 'A' && ch <= 'Z')
        {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return s;
}
}

std::string positionToString(Position position)
{
    switch (position)
    {
        case Position::Goalie:
            return "Goalie";
        case Position::LeftDefender:
            return "LeftDefender";
        case Position::RightDefender:
            return "RightDefender";
        case Position::CenterForward:
            return "CenterForward";
        case Position::LeftForward:
            return "LeftForward";
        case Position::RightForward:
            return "RightForward";
    }
    throw InputException(16, "Position", "Unknown position value");
}

std::string handToString(Hand hand)
{
    return (hand == Hand::Left) ? "Left" : "Right";
}

std::string statusToString(Status status)
{
    switch (status)
    {
        case Status::Ready:
            return "Ready";
        case Status::Injured:
            return "Injured";
        case Status::Suspended:
            return "Suspended";
    }
    throw InputException(17, "Status", "Unknown status value");
}

Position positionFromString(const std::string& text)
{
    std::string s = toLowerAscii(Input::trim(text));
    if (s == "goalie" || s == "1")
    {
        return Position::Goalie;
    }
    if (s == "leftdefender" || s == "left defender" || s == "2")
    {
        return Position::LeftDefender;
    }
    if (s == "rightdefender" || s == "right defender" || s == "3")
    {
        return Position::RightDefender;
    }
    if (s == "centerforward" || s == "center forward" || s == "4")
    {
        return Position::CenterForward;
    }
    if (s == "leftforward" || s == "left forward" || s == "5")
    {
        return Position::LeftForward;
    }
    if (s == "rightforward" || s == "right forward" || s == "6")
    {
        return Position::RightForward;
    }
    std::string msg = "Unknown position (expected English name or 1-6): '" + text + "'";
    throw InputException(16, "Position", msg.c_str());
}

Hand handFromString(const std::string& text)
{
    std::string s = toLowerAscii(Input::trim(text));
    if (s == "left" || s == "1")
    {
        return Hand::Left;
    }
    if (s == "right" || s == "2")
    {
        return Hand::Right;
    }
    std::string msg = "Unknown hand (expected Left/Right or 1-2): '" + text + "'";
    throw InputException(18, "Hand", msg.c_str());
}

Status statusFromString(const std::string& text)
{
    std::string s = toLowerAscii(Input::trim(text));
    if (s == "ready" || s == "1")
    {
        return Status::Ready;
    }
    if (s == "injured" || s == "2")
    {
        return Status::Injured;
    }
    if (s == "suspended" || s == "3")
    {
        return Status::Suspended;
    }
    std::string msg = "Unknown status (expected Ready/Injured/Suspended or 1-3): '" + text + "'";
    throw InputException(17, "Status", msg.c_str());
}

bool parseBoolToken(const std::string& raw)
{
    std::string s = toLowerAscii(Input::trim(raw));
    if (s == "yes" || s == "y" || s == "true" || s == "1")
    {
        return true;
    }
    if (s == "no" || s == "n" || s == "false" || s == "0")
    {
        return false;
    }
    std::string msg = "Invalid boolean value (expected yes/no): '" + raw + "'";
    throw InputException(15, "Active", msg.c_str());
}

bool isDefenderPosition(Position pos)
{
    return pos == Position::LeftDefender || pos == Position::RightDefender;
}

bool isForwardPosition(Position pos)
{
    return pos == Position::CenterForward ||
           pos == Position::LeftForward ||
           pos == Position::RightForward;
}

bool isFieldPosition(Position pos)
{
    return pos != Position::Goalie;
}

std::string fieldName(Field field)
{
    switch (field)
    {
        case Field::Number:
            return "Number";
        case Field::Surname:
            return "Surname";
        case Field::Name:
            return "Name";
        case Field::BirthDate:
            return "BirthDate";
        case Field::Age:
            return "Age";
        case Field::Position:
            return "Position";
        case Field::Height:
            return "Height";
        case Field::Weight:
            return "Weight";
        case Field::Hand:
            return "Hand";
        case Field::Status:
            return "Status";
        case Field::Active:
            return "Active";
        case Field::ContractEnd:
            return "ContractEnd";
        case Field::ContractDays:
            return "ContractDays";
        case Field::Games:
            return "Games";
        case Field::PenaltyMinutes:
            return "PenaltyMinutes";
        case Field::Goals:
            return "Goals";
        case Field::Assists:
            return "Assists";
        case Field::Points:
            return "Points";
        case Field::Rating:
            return "Rating";
        case Field::Gaa:
            return "GAA";
        case Field::SavePercent:
            return "SavePercent";
        case Field::Shutouts:
            return "Shutouts";
    }
    return "Unknown";
}

std::string opName(Op op)
{
    switch (op)
    {
        case Op::Equal:
            return "=";
        case Op::NotEqual:
            return "!=";
        case Op::Less:
            return "<";
        case Op::LessOrEqual:
            return "<=";
        case Op::Greater:
            return ">";
        case Op::GreaterOrEqual:
            return ">=";
    }
    return "=";
}

bool isNumericField(Field field)
{
    switch (field)
    {
        case Field::Number:
        case Field::Age:
        case Field::Height:
        case Field::Weight:
        case Field::ContractDays:
        case Field::Games:
        case Field::PenaltyMinutes:
        case Field::Goals:
        case Field::Assists:
        case Field::Points:
        case Field::Rating:
        case Field::Gaa:
        case Field::SavePercent:
        case Field::Shutouts:
            return true;
        default:
            return false;
    }
}

bool isDateField(Field field)
{
    return field == Field::BirthDate || field == Field::ContractEnd;
}

bool isEditableField(Field field)
{
    switch (field)
    {
        case Field::Number:
        case Field::Surname:
        case Field::Name:
        case Field::BirthDate:
        case Field::Height:
        case Field::Weight:
        case Field::Hand:
        case Field::Status:
        case Field::Active:
        case Field::ContractEnd:
            return true;
        default:
            return false;
    }
}

std::string seasonLabel(int year)
{
    int nextTwo = (year + 1) % 100;
    std::ostringstream ss;
    ss << year << "/" << std::setw(2) << std::setfill('0') << nextTwo;
    return ss.str();
}

std::string translit(const std::string& text)
{
    std::string res;
    for (unsigned char c : text)
    {
        if (std::isalnum(c) || c == '_' || c == '-')
        {
            res.push_back(static_cast<char>(c));
        }
        else if (c == ' ')
        {
            res.push_back('_');
        }
    }
    return res.empty() ? "Player" : res;
}

std::string formatTwo(double value)
{
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2) << value;
    return ss.str();
}

std::string padRight(const std::string& text, std::size_t width)
{
    if (text.size() >= width)
    {
        return text;
    }
    return text + std::string(width - text.size(), ' ');
}

std::string padLeft(const std::string& text, std::size_t width)
{
    if (text.size() >= width)
    {
        return text;
    }
    return std::string(width - text.size(), ' ') + text;
}

std::string positionFileName(Position pos)
{
    switch (pos)
    {
        case Position::Goalie:
            return "players_goalies.txt";
        case Position::LeftDefender:
            return "players_left_defenders.txt";
        case Position::RightDefender:
            return "players_right_defenders.txt";
        case Position::CenterForward:
            return "players_center_forwards.txt";
        case Position::LeftForward:
            return "players_left_forwards.txt";
        case Position::RightForward:
            return "players_right_forwards.txt";
    }
    return "players.txt";
}

std::string dirPrefixFromPath(const std::string& fullPath)
{
    std::size_t slash = fullPath.find_last_of("/\\");
    if (slash == std::string::npos)
    {
        return "";
    }
    return fullPath.substr(0, slash + 1);
}

template <typename T>
void binWritePod(std::ostream& out, const T& value)
{
    out.write(reinterpret_cast<const char*>(&value), sizeof(T));
    if (!out.good())
    {
        throw FileException(108, "binary", 0, "Failed to write binary data");
    }
}

template <typename T>
void binReadPod(std::istream& in, T& value)
{
    in.read(reinterpret_cast<char*>(&value), sizeof(T));
    if (!in.good())
    {
        throw FileException(109, "binary", 0, "Failed to read binary data");
    }
}

template void binWritePod<int>(std::ostream& out, const int& value);
template void binWritePod<std::uint32_t>(std::ostream& out, const std::uint32_t& value);
template void binWritePod<std::uint8_t>(std::ostream& out, const std::uint8_t& value);
template void binWritePod<double>(std::ostream& out, const double& value);

template void binReadPod<int>(std::istream& in, int& value);
template void binReadPod<std::uint32_t>(std::istream& in, std::uint32_t& value);
template void binReadPod<std::uint8_t>(std::istream& in, std::uint8_t& value);
template void binReadPod<double>(std::istream& in, double& value);

void binWriteString(std::ostream& out, const std::string& text)
{
    std::uint32_t len = static_cast<std::uint32_t>(text.size());
    binWritePod(out, len);
    if (len > 0)
    {
        out.write(text.data(), static_cast<std::streamsize>(len));
        if (!out.good())
        {
            throw FileException(108, "binary", 0, "Failed to write string to binary file");
        }
    }
}

std::string binReadString(std::istream& in)
{
    std::uint32_t len = 0;
    binReadPod(in, len);
    if (len > 65536)
    {
        throw FileException(110, "binary", 0, "Corrupted string length in binary file");
    }
    std::string text(len, '\0');
    if (len > 0)
    {
        in.read(&text[0], static_cast<std::streamsize>(len));
        if (!in.good())
        {
            throw FileException(109, "binary", 0, "Unexpected end of file while reading string from binary file");
        }
    }
    return text;
}
