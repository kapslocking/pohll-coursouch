#include "file_manager.h"
#include "deque.cpp"
#include "goalie.h"
#include "positions.h"

File::File(const std::string& path)
    : filePath(path)
{
}

const std::string& File::getPath() const
{
    return filePath;
}

void File::setPath(const std::string& path)
{
    filePath = path;
}

bool File::exists() const
{
    std::ifstream in(filePath);
    return in.is_open();
}

std::ofstream File::openWrite(std::ios::openmode mode) const
{
    std::ofstream out(filePath, mode);
    if (!out.is_open())
    {
        int code = ((mode & std::ios::binary) != 0) ? 104 : 101;
        throw FileException(code, filePath, 0, "Failed to open file for writing");
    }
    return out;
}

std::ifstream File::openRead(std::ios::openmode mode) const
{
    std::ifstream in(filePath, mode);
    if (!in.is_open())
    {
        int code = ((mode & std::ios::binary) != 0) ? 106 : 102;
        throw FileException(code, filePath, 0, "Failed to open file for reading");
    }
    return in;
}

void File::writeText(const std::string& content, bool append) const
{
    std::ios::openmode mode = std::ios::out | (append ? std::ios::app : std::ios::trunc);
    std::ofstream out = openWrite(mode);
    out << content;
    if (!out.good())
    {
        throw FileException(105, filePath, 0, "Failed to write to file");
    }
}

std::vector<std::string> File::readLines() const
{
    std::ifstream in = openRead();
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line))
    {
        lines.push_back(line);
    }
    return lines;
}

template <typename T>
TextFile<T>::TextFile(const std::string& path)
    : File(path)
{
}

template <typename T>
void TextFile<T>::save(const Deque<T>& deq) const
{
    std::ofstream out = openWrite();
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        out << *it << '\n';
    }
    if (!out.good())
    {
        throw FileException(105, filePath, 0, "Failed to write to text file");
    }
}

template <typename T>
void TextFile<T>::load(Deque<T>& deq) const
{
    std::ifstream in = openRead();
    Deque<T> loaded;
    int lineNo = 0;
    std::string line;
    while (std::getline(in, line))
    {
        ++lineNo;
        std::string trimmed = Input::trim(line);
        if (trimmed.empty() || trimmed[0] == '#')
        {
            continue;
        }
        std::istringstream ss(trimmed);
        T item;
        try
        {
            ss >> item;
        }
        catch (const InputException& ex)
        {
            throw FileException(103, filePath, lineNo, ex.what());
        }
        loaded.pushBack(item);
    }
    deq = static_cast<Deque<T>&&>(loaded);
}

template <typename T>
void TextFile<T>::append(const T& item) const
{
    std::ofstream out = openWrite(std::ios::out | std::ios::app);
    out << item << '\n';
    if (!out.good())
    {
        throw FileException(105, filePath, 0, "Failed to append to text file");
    }
}

template <typename T>
BinaryFile<T>::BinaryFile(const std::string& path)
    : File(path)
{
}

template <typename T>
void BinaryFile<T>::save(const Deque<T>& deq) const
{
    std::ofstream out = openWrite(std::ios::out | std::ios::binary | std::ios::trunc);
    const char magic[4] = {'H', 'D', 'E', 'Q'};
    std::uint32_t version = 1;
    std::uint32_t count = static_cast<std::uint32_t>(deq.size());
    out.write(magic, 4);
    out.write(reinterpret_cast<const char*>(&version), sizeof(version));
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (typename Deque<T>::ConstIterator it = deq.cbegin(); it != deq.cend(); ++it)
    {
        it->writeBinary(out);
    }
    if (!out.good())
    {
        throw FileException(105, filePath, 0, "Failed to write to binary file");
    }
}

template <typename T>
void BinaryFile<T>::load(Deque<T>& deq) const
{
    std::ifstream in = openRead(std::ios::in | std::ios::binary);
    char magic[4] = {0, 0, 0, 0};
    std::uint32_t version = 0;
    std::uint32_t count = 0;
    in.read(magic, 4);
    in.read(reinterpret_cast<char*>(&version), sizeof(version));
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in.good() || magic[0] != 'H' || magic[1] != 'D' || magic[2] != 'E' || magic[3] != 'Q' || version != 1)
    {
        throw FileException(107, filePath, 0, "Invalid binary deque file header");
    }
    Deque<T> loaded;
    for (std::uint32_t i = 0; i < count; ++i)
    {
        T item;
        item.readBinary(in);
        loaded.pushBack(item);
    }
    deq = static_cast<Deque<T>&&>(loaded);
}

template class TextFile<Goalie>;
template class TextFile<LeftDefender>;
template class TextFile<RightDefender>;
template class TextFile<CenterForward>;
template class TextFile<LeftForward>;
template class TextFile<RightForward>;

template class BinaryFile<Goalie>;
template class BinaryFile<LeftDefender>;
template class BinaryFile<RightDefender>;
template class BinaryFile<CenterForward>;
template class BinaryFile<LeftForward>;
template class BinaryFile<RightForward>;
