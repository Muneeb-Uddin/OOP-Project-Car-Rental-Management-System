#include "PremiumCar.h"
#include "Utils.h"

void PremiumCar::displayInfo() const
{
    vector<string> lines = {
        "*** PREMIUM CAR ***",
        "Car ID         : " + to_string(id),
        "Brand          : " + brand,
        "Model          : " + model,
        "Base Rent/Day  : Rs. " + to_string((int)rentPerDay),
        "Premium Charge : Rs. " + to_string((int)premiumCharge),
        "Total Rent/Day : Rs. " + to_string((int)getTotalRent()),
        "Features       : " + features,
        "Status         : " + string(isRented ? "RENTED" : "Available")
    };
    printBox(lines);
}

void PremiumCar::saveToFile(ofstream& file) const
{
    string b = brand, m = model, f = features;
    for(char& ch : b) if(ch == ' ') ch = '_';
    for(char& ch : m) if(ch == ' ') ch = '_';
    for(char& ch : f) if(ch == ' ') ch = '_';
    file << "PREMIUM " << id << " " << b << " " << m << " " << rentPerDay << " " << isRented << " " << f << " " << premiumCharge << "\n";
}

void PremiumCar::loadFromFile(ifstream& file)
{
    file >> id >> brand >> model >> rentPerDay >> isRented >> features >> premiumCharge;
    for(char& ch : brand) if(ch == '_') ch = ' ';
    for(char& ch : model) if(ch == '_') ch = ' ';
    for(char& ch : features) if(ch == '_') ch = ' ';
}
