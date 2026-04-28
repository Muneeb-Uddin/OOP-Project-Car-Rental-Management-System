#ifndef RENTALSYSTEM_H
#define RENTALSYSTEM_H

#include "Storage.h"
#include "Car.h"
#include "PremiumCar.h"
#include "Customer.h"
#include "Rental.h"
#include "Exceptions.h"
#include <iostream>
#include <fstream>
using namespace std;

class RentalSystem
{
private:
    Storage<Vehicle> cars;
    Storage<Customer> customers;
    Storage<Rental> rentals;
    int nextRentalId;

public:
    RentalSystem() : nextRentalId(1) {}

    // car operations
    void addCar();
    void displayAllCars() const;

    // search overloading - same name, different parameters
    int searchCar(int id) const;
    int searchCar(const string& brandOrModel) const;

    void searchCarDetails() const;
    void removeCar();
    void removeCustomer();

    // customer operations
    void registerCustomer();
    void displayAllCustomers() const;
    void searchCustomerDetails() const;

    // rental operations
    void rentCar();
    void returnCar();
    void displayRevenue() const;

    // file handling
    void saveAll() const;
    void loadAll();

    // menu
    void displayMenu() const;
    void run();
};

#endif
