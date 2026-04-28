#ifndef RENTAL_H
#define RENTAL_H

#include <iostream>
#include <fstream>
using namespace std;

class Car; // forward declaration for friend function

class Rental
{
private:
    int rentalId;
    int customerId;
    int carId;
    int agreedDays;
    int extraDays;
    float totalCost;
    bool isReturned;

public:
    Rental(int rentalId, int customerId, int carId, int agreedDays)
        : rentalId(rentalId), customerId(customerId), carId(carId),
          agreedDays(agreedDays), extraDays(0), totalCost(0), isReturned(false) {}

    Rental() // default constructor for file loading
        : rentalId(0), customerId(0), carId(0), agreedDays(0), extraDays(0), totalCost(0), isReturned(false) {}

    void displayInfo() const;

    int getRentalId() const { return rentalId; }
    int getCustomerId() const { return customerId; }
    int getCarId() const { return carId; }
    int getAgreedDays() const { return agreedDays; }
    int getExtraDays() const { return extraDays; }
    float getTotalCost() const { return totalCost; }
    bool getIsReturned() const { return isReturned; }

    void setExtraDays(int days) { extraDays = days; }
    void setTotalCost(float cost) { totalCost = cost; }
    void setIsReturned(bool status) { isReturned = status; }

    void saveToFile(ofstream& file) const;
    void loadFromFile(ifstream& file);

    friend float calculateBill(const Rental& r, const Car& c); // friend function
};

#endif
