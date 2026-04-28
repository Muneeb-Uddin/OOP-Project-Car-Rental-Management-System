#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "Person.h"
#include <list>
#include <fstream>

class Customer : public Person
{
private:
    int totalRentals;
    int loyaltyPoints;
    list<int> rentalHistory; // STL list - stores rental IDs

public:
    Customer(int id, string name, string phone, string address)
        : Person(id, name, phone, address), totalRentals(0), loyaltyPoints(0) {}

    void displayInfo() const override;

    int getTotalRentals() const { return totalRentals; }
    int getLoyaltyPoints() const { return loyaltyPoints; }

    void addRental(int rentalId)
    {
        totalRentals++;
        loyaltyPoints += 10; // 10 points per completed rental
        rentalHistory.push_back(rentalId);
    }

    void displayRentalHistory() const;
    void saveToFile(ofstream& file) const;
    void loadFromFile(ifstream& file);
};

#endif
