#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <iostream>
#include <string>

class AppException : public std::exception
{
protected:
    int code;
    std::string message;

public:
    AppException(int code, const std::string& msg);

    int getCode() const;
    const std::string& getMessage() const;
    const char* what() const noexcept override;

    friend std::ostream& operator<<(std::ostream& out, const AppException& ex);
};

class InputException : public AppException
{
private:
    std::string field;

public:
    InputException(int code, const std::string& fieldName, const std::string& msg);

    const std::string& getField() const;
};

class FileException : public AppException
{
private:
    std::string filename;
    int line;

public:
    FileException(int code, const std::string& filePath, int lineNumber, const std::string& msg);

    const std::string& getFilename() const;
    int getLine() const;
};

class ContainerException : public AppException
{
private:
    int index;

public:
    ContainerException(int code, int indexValue, const std::string& msg);

    int getIndex() const;
};

#endif
