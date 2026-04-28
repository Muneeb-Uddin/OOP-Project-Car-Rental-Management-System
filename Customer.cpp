#include "Customer.h"
#include "Utils.h"

void Customer::displayInfo() const
{
    vector<string> lines = {
        "Customer ID    : " + to_string(id),
        "Name           : " + name,
        "Phone          : " + phone,
        "Address        : " + address,
        "Total Rentals  : " + to_string(totalRentals),
        "Loyalty Points : " + to_string(loyaltyPoints)
    };
    printBox(lines);
}

void Customer::displayRentalHistory() const
{
    if(rentalHistory.empty())
    {
        cout << "No rental history found.\n";
        return;
    }
    cout << "Rental History (IDs): ";
    for(auto& rid : rentalHistory)
        cout << rid << " ";
    cout << "\n";
}

void Customer::saveToFile(ofstream& file) const
{
    string n = name, a = address;
    for(char& ch : n) if(ch == ' ') ch = '_';
    for(char& ch : a) if(ch == ' ') ch = '_';
    file << id << " " << n << " " << phone << " " << a << " " << totalRentals << " " << loyaltyPoints << "\n";
}

void Customer::loadFromFile(ifstream& file)
{
    file >> id >> name >> phone >> address >> totalRentals >> loyaltyPoints;
    for(char& ch : name) if(ch == '_') ch = ' ';
    for(char& ch : address) if(ch == '_') ch = ' ';
}
