#include "Car.h"
#include "PremiumCar.h"
#include "Rental.h"
#include "Utils.h"

int Car::totalCars = 0;

void Car::displayInfo() const
{
    vector<string> lines = 
    {
        "Car ID        : " + to_string(id),
        "Brand         : " + brand,
        "Model         : " + model,
        "Rent Per Day  : Rs. " + to_string((int)rentPerDay),
        "Status        : " + string(isRented ? "RENTED" : "Available")
    };
    printBox(lines);
}

bool Car::operator==(const Car& other) const
{
    return this->id == other.id;
}

ostream& operator<<(ostream& out, const Car& c)
{
    out << c.id << " " << c.brand << " " << c.model << " " << c.rentPerDay << " " << c.isRented;
    return out;
}

float calculateBill(const Rental& r, const Car& c)
{
    // check if this is a premium car using dynamic cast
    const PremiumCar* pc = dynamic_cast<const PremiumCar*>(&c);

    if(pc != nullptr)
    {
        // premium car calculation
        float totalRent = pc->getTotalRent(); // base + premium charge
        float base = totalRent * r.agreedDays;
        float late = 0;
        if(r.extraDays > 0)
            late = totalRent * 2.0f * r.extraDays; // 2x late fee for premium
        return base + late;
    }
    else
    {
        // regular car calculation
        float base = c.rentPerDay * r.agreedDays;
        float late = 0;
        if(r.extraDays > 0)
            late = c.rentPerDay * 1.5f * r.extraDays; // 1.5x late fee for regular
        return base + late;
    }
}

void Car::saveToFile(ofstream& file) const
{
    // replace spaces with _ for clean file storage like PF project
    string b = brand, m = model;
    for(char& ch : b) if(ch == ' ') ch = '_';
    for(char& ch : m) if(ch == ' ') ch = '_';
    file << "CAR " << id << " " << b << " " << m << " " << rentPerDay << " " << isRented << "\n";
}

void Car::loadFromFile(ifstream& file)
{
    file >> id >> brand >> model >> rentPerDay >> isRented;
    for(char& ch : brand) if(ch == '_') ch = ' ';
    for(char& ch : model) if(ch == '_') ch = ' ';
}
