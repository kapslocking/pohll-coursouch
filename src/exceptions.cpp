#include "exceptions.h"

AppException::AppException(int code, const std::string& msg)
    : code(code),
      message(msg)
{
}

int AppException::getCode() const
{
    return code;
}

const std::string& AppException::getMessage() const
{
    return message;
}

const char* AppException::what() const noexcept
{
    return message.c_str();
}

std::ostream& operator<<(std::ostream& out, const AppException& ex)
{
    out << "[Error #" << ex.code << "] " << ex.message;
    return out;
}

InputException::InputException(int code, const std::string& fieldName, const std::string& msg)
    : AppException(code, msg),
      field(fieldName)
{
}

const std::string& InputException::getField() const
{
    return field;
}

FileException::FileException(int code, const std::string& filePath, int lineNumber, const std::string& msg)
    : AppException(code, msg),
      filename(filePath),
      line(lineNumber)
{
}

const std::string& FileException::getFilename() const
{
    return filename;
}

int FileException::getLine() const
{
    return line;
}

ContainerException::ContainerException(int code, int indexValue, const std::string& msg)
    : AppException(code, msg),
      index(indexValue)
{
}

int ContainerException::getIndex() const
{
    return index;
}
