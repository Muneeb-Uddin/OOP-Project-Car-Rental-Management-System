#ifndef PREMIUMCAR_H
#define PREMIUMCAR_H

#include "Car.h"

// multilevel inheritance: Vehicle -> Car -> PremiumCar
class PremiumCar : public Car
{
private:
    string features;
    float premiumCharge;

public:
    PremiumCar(int id, string brand, string model, float rentPerDay, string features, float premiumCharge)
        : Car(id, brand, model, rentPerDay), features(features), premiumCharge(premiumCharge) {}

    void displayInfo() const override; // polymorphism - different display from Car

    float getTotalRent() const { return rentPerDay + premiumCharge; }
    string getFeatures() const { return features; }

    void saveToFile(ofstream& file) const;
    void loadFromFile(ifstream& file);
};

#endif
