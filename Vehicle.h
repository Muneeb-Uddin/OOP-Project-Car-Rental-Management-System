#ifndef VEHICLE_H
#define VEHICLE_H

#include <iostream>
#include <string>
using namespace std;

// abstract base class - cannot instantiate directly
class Vehicle
{
protected:
    int id;
    string brand;
    string model;
    float rentPerDay;
    bool isRented;

public:
    Vehicle(int id, string brand, string model, float rentPerDay)
        : id(id), brand(brand), model(model), rentPerDay(rentPerDay), isRented(false) {}

    virtual void displayInfo() const = 0; // pure virtual - makes Vehicle abstract

    virtual ~Vehicle() {}

    int getId() const { return id; }
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    float getRentPerDay() const { return rentPerDay; }
    bool getIsRented() const { return isRented; }
    void setIsRented(bool status) { isRented = status; }
    void setRentPerDay(float rent) { rentPerDay = rent; }
};

#endif
