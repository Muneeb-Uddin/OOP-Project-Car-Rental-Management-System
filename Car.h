#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"
#include "Exceptions.h"
#include <fstream>

class Rental; // forward declaration for friend function

class Car : public Vehicle
{
private:
    static int totalCars; // shared across all Car objects - static member

public:
    Car(int id, string brand, string model, float rentPerDay)
        : Vehicle(id, brand, model, rentPerDay)
    {
        totalCars++;
    }

    ~Car() { totalCars--; }

    void displayInfo() const override;

    static int getTotalCars() { return totalCars; } // static function

    bool operator==(const Car& other) const; // operator overloading
    friend ostream& operator<<(ostream& out, const Car& c);

    friend float calculateBill(const Rental& r, const Car& c); // friend function

    void saveToFile(ofstream& file) const;
    void loadFromFile(ifstream& file);
};

#endif
