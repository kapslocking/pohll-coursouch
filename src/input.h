#ifndef INPUT_H
#define INPUT_H

#include "exceptions.h"
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace Input
{
std::string trim(const std::string& text);

std::vector<std::string> splitColumns(const std::string& line);

void validateLettersText(const std::string& value, const std::string& fieldName, std::size_t maxLen = 40);

void validateNonEmptyText(const std::string& value, const std::string& fieldName, std::size_t maxLen = 80);

int parseIntStrict(const std::string& raw, const std::string& fieldName);

double parseDoubleStrict(const std::string& raw, const std::string& fieldName);

template <typename T>
void checkRange(const T& value, const T& low, const T& high, const std::string& fieldName);

int readInt(const std::string& prompt,
                const std::string& fieldName,
                int low,
                int high,
                std::istream& in = std::cin,
                std::ostream& out = std::cout);

double readDouble(const std::string& prompt,
                      const std::string& fieldName,
                      double low,
                      double high,
                      std::istream& in = std::cin,
                      std::ostream& out = std::cout);

std::string readString(const std::string& prompt,
                       const std::string& fieldName,
                       std::size_t maxLen = 40,
                       std::istream& in = std::cin,
                       std::ostream& out = std::cout);

bool readBool(const std::string& prompt,
                  std::istream& in = std::cin,
                  std::ostream& out = std::cout);
}

#endif
