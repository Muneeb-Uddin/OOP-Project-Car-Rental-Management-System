#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>
using namespace std;

// base exception class for all rental system errors
class RentalException : public exception
{
private:
    string message;
public:
    RentalException(string msg) : message(msg) {}
    const char* what() const noexcept override
    {
        return message.c_str();
    }
};

class CarNotFoundException : public RentalException
{
public:
    CarNotFoundException(string msg) : RentalException(msg) {}
};

class CarAlreadyRentedException : public RentalException
{
public:
    CarAlreadyRentedException(string msg) : RentalException(msg) {}
};

class CustomerNotFoundException : public RentalException
{
public:
    CustomerNotFoundException(string msg) : RentalException(msg) {}
};

class InvalidInputException : public RentalException
{
public:
    InvalidInputException(string msg) : RentalException(msg) {}
};

class StorageFullException : public RentalException
{
public:
    StorageFullException(string msg) : RentalException(msg) {}
};

#endif
