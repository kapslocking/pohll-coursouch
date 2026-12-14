#include "input.h"
#include <cctype>

namespace Input
{
static bool isEnglishLetter(unsigned char ch) noexcept
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static std::string toLowerAscii(std::string s)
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

std::string trim(const std::string& text)
{
    const char* ws = " \t\r\n";
    std::size_t begin = text.find_first_not_of(ws);
    if (begin == std::string::npos)
    {
        return "";
    }
    std::size_t end = text.find_last_not_of(ws);
    return text.substr(begin, end - begin + 1);
}

std::vector<std::string> splitColumns(const std::string& line)
{
    std::vector<std::string> cols;
    std::size_t i = 0;
    std::size_t n = line.size();
    while (i < n)
    {
        while (i < n && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r'))
        {
            ++i;
        }
        if (i >= n)
        {
            break;
        }
        std::size_t start = i;
        while (i < n)
        {
            if (line[i] == '\t' || line[i] == '\r')
            {
                break;
            }
            if (line[i] == ' ' && (i + 1 < n && line[i + 1] == ' '))
            {
                break;
            }
            ++i;
        }
        std::string token = trim(line.substr(start, i - start));
        if (!token.empty())
        {
            cols.push_back(token);
        }
    }
    return cols;
}

void validateLettersText(const std::string& value, const std::string& fieldName, std::size_t maxLen)
{
    std::string clean = trim(value);
    if (clean.empty())
    {
        std::string msg = fieldName + ": string cannot be empty";
        throw InputException(1, fieldName, msg);
    }
    if (clean.size() > maxLen)
    {
        std::string msg = fieldName + ": exceeds maximum length (" + std::to_string(maxLen) + ")";
        throw InputException(2, fieldName, msg);
    }
    for (unsigned char ch : clean)
    {
        if (!isEnglishLetter(ch) && ch != '-')
        {
            std::string msg = fieldName + ": only English letters (A-Z, a-z) and '-' are allowed";
            throw InputException(3, fieldName, msg);
        }
    }
}

void validateNonEmptyText(const std::string& value, const std::string& fieldName, std::size_t maxLen)
{
    std::string clean = trim(value);
    if (clean.empty())
    {
        std::string msg = fieldName + ": value cannot be empty";
        throw InputException(1, fieldName, msg);
    }
    if (clean.size() > maxLen)
    {
        std::string msg = fieldName + ": exceeds maximum length (" + std::to_string(maxLen) + ")";
        throw InputException(2, fieldName, msg);
    }
    for (unsigned char ch : clean)
    {
        if (!std::isprint(ch))
        {
            std::string msg = fieldName + ": only printable characters are allowed";
            throw InputException(3, fieldName, msg);
        }
    }
}

int parseIntStrict(const std::string& raw, const std::string& fieldName)
{
    std::string clean = trim(raw);
    if (clean.empty())
    {
        std::string msg = fieldName + ": expected an integer";
        throw InputException(5, fieldName, msg);
    }
    std::size_t parsed = 0;
    int val = 0;
    try
    {
        val = std::stoi(clean, &parsed);
    }
    catch (...)
    {
        std::string msg = fieldName + ": invalid integer ('" + clean + "')";
        throw InputException(5, fieldName, msg);
    }
    if (parsed != clean.size())
    {
        std::string msg = fieldName + ": trailing characters after integer ('" + clean + "')";
        throw InputException(6, fieldName, msg);
    }
    return val;
}

double parseDoubleStrict(const std::string& raw, const std::string& fieldName)
{
    std::string clean = trim(raw);
    if (clean.empty())
    {
        std::string msg = fieldName + ": expected a number";
        throw InputException(7, fieldName, msg);
    }
    for (char& ch : clean)
    {
        if (ch == ',')
        {
            ch = '.';
        }
    }
    std::size_t parsed = 0;
    double val = 0.0;
    try
    {
        val = std::stod(clean, &parsed);
    }
    catch (...)
    {
        std::string msg = fieldName + ": invalid number ('" + clean + "')";
        throw InputException(7, fieldName, msg);
    }
    if (parsed != clean.size())
    {
        std::string msg = fieldName + ": trailing characters after number ('" + clean + "')";
        throw InputException(8, fieldName, msg);
    }
    return val;
}

template <typename T>
void checkRange(const T& value, const T& low, const T& high, const std::string& fieldName)
{
    if (value < low || value > high)
    {
        std::ostringstream ss;
        ss << fieldName << ": value must be in range [" << low << "; " << high << "]";
        throw InputException(4, fieldName, ss.str());
    }
}

template void checkRange<int>(const int& value, const int& low, const int& high, const std::string& fieldName);
template void checkRange<double>(const double& value, const double& low, const double& high, const std::string& fieldName);

int readInt(const std::string& prompt,
                const std::string& fieldName,
                int low,
                int high,
                std::istream& in,
                std::ostream& out)
{
    std::string line;
    while (true)
    {
        out << prompt;
        if (!std::getline(in, line))
        {
            throw InputException(9, fieldName, "Unexpected end of input stream");
        }
        try
        {
            int val = parseIntStrict(line, fieldName);
            checkRange(val, low, high, fieldName);
            return val;
        }
        catch (const InputException& ex)
        {
            out << ex << '\n';
        }
    }
}

double readDouble(const std::string& prompt,
                      const std::string& fieldName,
                      double low,
                      double high,
                      std::istream& in,
                      std::ostream& out)
{
    std::string line;
    while (true)
    {
        out << prompt;
        if (!std::getline(in, line))
        {
            throw InputException(9, fieldName, "Unexpected end of input stream");
        }
        try
        {
            double val = parseDoubleStrict(line, fieldName);
            checkRange(val, low, high, fieldName);
            return val;
        }
        catch (const InputException& ex)
        {
            out << ex << '\n';
        }
    }
}

std::string readString(const std::string& prompt,
                       const std::string& fieldName,
                       std::size_t maxLen,
                       std::istream& in,
                       std::ostream& out)
{
    std::string line;
    while (true)
    {
        out << prompt;
        if (!std::getline(in, line))
        {
            throw InputException(9, fieldName, "Unexpected end of input stream");
        }
        try
        {
            std::string clean = trim(line);
            validateLettersText(clean, fieldName, maxLen);
            return clean;
        }
        catch (const InputException& ex)
        {
            out << ex << '\n';
        }
    }
}

bool readBool(const std::string& prompt, std::istream& in, std::ostream& out)
{
    std::string line;
    while (true)
    {
        out << prompt;
        if (!std::getline(in, line))
        {
            throw InputException(9, "Active", "Unexpected end of input stream");
        }
        std::string s = toLowerAscii(trim(line));
        if (s == "yes" || s == "y" || s == "true" || s == "1")
        {
            return true;
        }
        if (s == "no" || s == "n" || s == "false" || s == "0")
        {
            return false;
        }
        out << "[Error #10] Please enter yes/no (or y/n, 1/0).\n";
    }
}
}
