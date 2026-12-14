#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "deque.h"
#include "exceptions.h"
#include "input.h"
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

class File
{
protected:
    std::string filePath;

public:
    explicit File(const std::string& path);
    virtual ~File() = default;

    const std::string& getPath() const;
    void setPath(const std::string& path);

    bool exists() const;

    std::ofstream openWrite(std::ios::openmode mode = std::ios::out | std::ios::trunc) const;
    std::ifstream openRead(std::ios::openmode mode = std::ios::in) const;

    void writeText(const std::string& content, bool append = false) const;
    std::vector<std::string> readLines() const;
};

template <typename T>
class TextFile : public File
{
public:
    explicit TextFile(const std::string& path);

    void save(const Deque<T>& deq) const;
    void load(Deque<T>& deq) const;
    void append(const T& item) const;
};

template <typename T>
class BinaryFile : public File
{
public:
    explicit BinaryFile(const std::string& path);

    void save(const Deque<T>& deq) const;
    void load(Deque<T>& deq) const;
};

#endif
