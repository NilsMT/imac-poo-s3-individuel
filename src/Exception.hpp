#pragma once
#include <exception>
#include <string>

class Exception : std::exception
{
public:
    std::string desc;

    Exception(std::string _desc)
    {
        desc = _desc;
    };

    Exception()
    {
        desc = "";
    }

    virtual const char *what() const noexcept
    {
        return desc.c_str();
    }
};

class AddFrameException : public Exception
{
public:
    AddFrameException(std::string _desc) : Exception(_desc)
    {
    }
};

class AddPrimitiveFrameException : public Exception
{
public:
    AddPrimitiveFrameException(std::string _desc) : Exception(_desc)
    {
    }
};