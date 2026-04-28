#include "Rental.h"

void Rental::displayInfo() const
{
    cout << "----------------------------------------\n";
    cout << "Rental ID    : " << rentalId << "\n";
    cout << "Customer ID  : " << customerId << "\n";
    cout << "Car ID       : " << carId << "\n";
    cout << "Agreed Days  : " << agreedDays << "\n";
    if(extraDays > 0)
        cout << "Extra Days   : " << extraDays << "\n";
    cout << "Total Cost   : Rs. " << totalCost << "\n";
    cout << "Status       : " << (isReturned ? "Returned" : "Active") << "\n";
    cout << "----------------------------------------\n";
}

void Rental::saveToFile(ofstream& file) const
{
    file << rentalId << " " << customerId << " " << carId << " "
         << agreedDays << " " << extraDays << " " << totalCost << " " << isReturned << "\n";
}

void Rental::loadFromFile(ifstream& file)
{
    file >> rentalId >> customerId >> carId >> agreedDays >> extraDays >> totalCost >> isReturned;
}
