#include "RentalSystem.h"
#include "Utils.h"

// ==================== CAR OPERATIONS ====================

void RentalSystem::addCar()
{
    printHeader("ADD NEW CAR");

    int type;
    cout << "\n  1. Regular Car\n  2. Premium Car\n";
    cout << "\n  Enter type: ";
    if(!readInt(type) || (type != 1 && type != 2))
        throw InvalidInputException("Invalid car type. Enter 1 or 2");

    int id;
    cout << "  Enter Car ID: ";
    if(!readInt(id))
        throw InvalidInputException("Car ID must be a number");

    if(searchCar(id) != -1)
        throw InvalidInputException("Car ID " + to_string(id) + " already exists");

    string brand, model;
    float rent;

    cout << "  Enter Brand: ";
    if(!readString(brand))
        throw InvalidInputException("Brand cannot be empty");

    cout << "  Enter Model: ";
    if(!readString(model))
        throw InvalidInputException("Model cannot be empty");

    cout << "  Enter Rent Per Day (Rs.): ";
    if(!readFloat(rent))
        throw InvalidInputException("Rent must be a valid number");

    if(rent <= 0)
        throw InvalidInputException("Rent must be greater than 0");

    if(type == 1)
    {
        cars.add(new Car(id, brand, model, rent));
    }
    else
    {
        string features;
        float premiumCharge;

        cout << "  Enter Features (e.g. GPS Sunroof): ";
        if(!readString(features))
            throw InvalidInputException("Features cannot be empty");

        cout << "  Enter Premium Charge Per Day (Rs.): ";
        if(!readFloat(premiumCharge))
            throw InvalidInputException("Premium charge must be a valid number");

        if(premiumCharge <= 0)
            throw InvalidInputException("Premium charge must be greater than 0");

        cars.add(new PremiumCar(id, brand, model, rent, features, premiumCharge));
    }

    printDivider();
    cout << "  *** Car Added Successfully! ***\n";
    cout << "  Total Cars in System: " << Car::getTotalCars() << "\n";
    pauseScreen();
}

void RentalSystem::displayAllCars() const
{
    printHeader("ALL CARS LIST");

    if(cars.isEmpty())
    {
        cout << "\n  *** No cars in system! ***\n";
        pauseScreen();
        return;
    }

    cout << "\n  1. Display All Cars\n";
    cout << "  2. Display Regular Cars Only\n";
    cout << "  3. Display Premium Cars Only\n";
    cout << "\n  Enter choice: ";

    int filter;
    if(!readInt(filter) || filter < 1 || filter > 3)
    {
        cout << "\n  *** Invalid choice! Showing all cars ***\n\n";
        filter = 1;
    }

    string filterLabel = (filter == 1) ? "ALL CARS" : (filter == 2) ? "REGULAR CARS" : "PREMIUM CARS";
    cout << "\n  --- " << filterLabel << " ---\n\n";

    int count = 0;
    for(int i = 0; i < cars.getCount(); i++)
    {
        bool isPremium = (dynamic_cast<PremiumCar*>(cars.get(i)) != nullptr);

        if(filter == 2 && isPremium) continue;
        if(filter == 3 && !isPremium) continue;

        count++;
        cout << "\n  Car #" << count << "\n";
        cars.get(i)->displayInfo();
    }

    if(count == 0)
        cout << "  *** No cars found for this filter! ***\n";
    else
        cout << "\n  Total Shown: " << count << "\n";

    pauseScreen();
}

int RentalSystem::searchCar(int id) const
{
    return cars.searchById(id);
}

// function overloading - same name different parameter
int RentalSystem::searchCar(const string& brandOrModel) const
{
    int result = cars.searchByBrand(brandOrModel);
    if(result == -1)
        result = cars.searchByModel(brandOrModel);
    return result;
}

void RentalSystem::searchCarDetails() const
{
    printHeader("SEARCH CAR");

    cout << "\n  1. Search by ID\n  2. Search by Brand or Model\n";
    cout << "\n  Enter choice: ";

    int choice;
    if(!readInt(choice) || (choice != 1 && choice != 2))
        throw InvalidInputException("Enter 1 or 2 only");

    int index = -1;

    if(choice == 1)
    {
        int id;
        cout << "  Enter Car ID: ";
        if(!readInt(id))
            throw InvalidInputException("Car ID must be a number");
        index = searchCar(id);
    }
    else
    {
        string keyword;
        cout << "  Enter Brand or Model: ";
        if(!readString(keyword))
            throw InvalidInputException("Search keyword cannot be empty");
        index = searchCar(keyword);
    }

    if(index == -1)
        throw CarNotFoundException("Car not found in system");

    printDivider();
    cars.get(index)->displayInfo();
    pauseScreen();
}

void RentalSystem::removeCar()
{
    printHeader("REMOVE CAR");

    int id;
    cout << "\n  Enter Car ID to remove: ";
    if(!readInt(id))
        throw InvalidInputException("Car ID must be a number");

    int index = searchCar(id);
    if(index == -1)
        throw CarNotFoundException("Car ID " + to_string(id) + " not found");

    Vehicle* v = cars.get(index);
    if(v->getIsRented())
        throw InvalidInputException("Cannot remove a car that is currently rented");

    printDivider();
    v->displayInfo();

    int confirm;
    cout << "  Are you sure? (1 = Yes, 0 = No): ";
    if(!readInt(confirm))
        throw InvalidInputException("Invalid confirmation input");

    if(confirm != 1)
    {
        cout << "\n  *** Removal cancelled ***\n";
        pauseScreen();
        return;
    }

    cars.remove(index);
    cout << "\n  *** Car removed successfully! ***\n";
    cout << "  Total Cars remaining: " << Car::getTotalCars() << "\n";
    pauseScreen();
}

void RentalSystem::removeCustomer()
{
    printHeader("REMOVE CUSTOMER");

    int id;
    cout << "\n  Enter Customer ID to remove: ";
    if(!readInt(id))
        throw InvalidInputException("Customer ID must be a number");

    int index = customers.searchById(id);
    if(index == -1)
        throw CustomerNotFoundException("Customer ID " + to_string(id) + " not found");

    for(int i = 0; i < rentals.getCount(); i++)
    {
        if(rentals.get(i)->getCustomerId() == id && !rentals.get(i)->getIsReturned())
            throw InvalidInputException("Cannot remove customer with active rentals");
    }

    printDivider();
    customers.get(index)->displayInfo();

    int confirm;
    cout << "  Are you sure? (1 = Yes, 0 = No): ";
    if(!readInt(confirm))
        throw InvalidInputException("Invalid confirmation input");

    if(confirm != 1)
    {
        cout << "\n  *** Removal cancelled ***\n";
        pauseScreen();
        return;
    }

    customers.remove(index);
    cout << "\n  *** Customer removed successfully! ***\n";
    pauseScreen();
}

// ==================== CUSTOMER OPERATIONS ====================

void RentalSystem::registerCustomer()
{
    printHeader("REGISTER NEW CUSTOMER");

    int id;
    cout << "\n  Enter Customer ID: ";
    if(!readInt(id))
        throw InvalidInputException("Customer ID must be a number");

    if(customers.searchById(id) != -1)
        throw InvalidInputException("Customer ID " + to_string(id) + " already exists");

    string name, phone, address;

    cout << "  Enter Full Name: ";
    if(!readString(name))
        throw InvalidInputException("Name cannot be empty");

    cout << "  Enter Phone: ";
    if(!readString(phone))
        throw InvalidInputException("Phone cannot be empty");

    cout << "  Enter Address: ";
    if(!readString(address))
        throw InvalidInputException("Address cannot be empty");

    customers.add(new Customer(id, name, phone, address));

    printDivider();
    cout << "  *** Customer Registered Successfully! ***\n";
    cout << "  Customer ID : " << id << "\n";
    cout << "  Name        : " << name << "\n";
    pauseScreen();
}

void RentalSystem::displayAllCustomers() const
{
    printHeader("ALL CUSTOMERS");

    if(customers.isEmpty())
    {
        cout << "\n  *** No customers registered! ***\n";
        pauseScreen();
        return;
    }

    cout << "  Total Customers: " << customers.getCount() << "\n\n";
    for(int i = 0; i < customers.getCount(); i++)
    {
        cout << "\n  Customer #" << i + 1 << "\n";
        customers.get(i)->displayInfo();
    }

    pauseScreen();
}

void RentalSystem::searchCustomerDetails() const
{
    printHeader("SEARCH CUSTOMER");

    cout << "\n  1. Search by ID\n  2. Search by Name\n";
    cout << "\n  Enter choice: ";

    int choice;
    if(!readInt(choice) || (choice != 1 && choice != 2))
        throw InvalidInputException("Enter 1 or 2 only");

    int index = -1;

    if(choice == 1)
    {
        int id;
        cout << "  Enter Customer ID: ";
        if(!readInt(id))
            throw InvalidInputException("Customer ID must be a number");
        index = customers.searchById(id);
    }
    else
    {
        string name;
        cout << "  Enter Customer Name: ";
        if(!readString(name))
            throw InvalidInputException("Name cannot be empty");

        // search by name - case insensitive
        for(int i = 0; i < customers.getCount(); i++)
        {
            if(toLower(customers.get(i)->getName()).find(toLower(name)) != string::npos)
            {
                index = i;
                break;
            }
        }
    }

    if(index == -1)
        throw CustomerNotFoundException("Customer not found in system");

    printDivider();
    customers.get(index)->displayInfo();

    // show their active rentals
    cout << "\n  --- Active Rentals ---\n";
    bool hasActive = false;
    for(int i = 0; i < rentals.getCount(); i++)
    {
        if(rentals.get(i)->getCustomerId() == customers.get(index)->getId() && !rentals.get(i)->getIsReturned())
        {
            rentals.get(i)->displayInfo();
            hasActive = true;
        }
    }
    if(!hasActive)
        cout << "  No active rentals.\n";

    pauseScreen();
}

// ==================== RENTAL OPERATIONS ====================

void RentalSystem::rentCar()
{
    printHeader("RENT A CAR");

    int cid;
    cout << "\n  Enter Customer ID: ";
    if(!readInt(cid))
        throw InvalidInputException("Customer ID must be a number");

    int ci = customers.searchById(cid);
    if(ci == -1)
        throw CustomerNotFoundException("Customer ID " + to_string(cid) + " not found. Register first.");

    printDivider();
    customers.get(ci)->displayInfo();

    int carid;
    cout << "  Enter Car ID to rent: ";
    if(!readInt(carid))
        throw InvalidInputException("Car ID must be a number");

    int carIndex = searchCar(carid);
    if(carIndex == -1)
        throw CarNotFoundException("Car ID " + to_string(carid) + " not found");

    Vehicle* v = cars.get(carIndex);
    if(v->getIsRented())
        throw CarAlreadyRentedException("This car is already rented out");

    printDivider();
    v->displayInfo();

    int days;
    cout << "  Enter Number of Days: ";
    if(!readInt(days))
        throw InvalidInputException("Days must be a number");

    if(days <= 0)
        throw InvalidInputException("Days must be greater than 0");

    float cost;
    PremiumCar* pc = dynamic_cast<PremiumCar*>(v);
    if(pc != nullptr)
        cost = pc->getTotalRent() * days;
    else
        cost = v->getRentPerDay() * days;

    Rental* r = new Rental(nextRentalId++, cid, carid, days);
    r->setTotalCost(cost);
    v->setIsRented(true);
    rentals.add(r);

    printDivider();
    cout << "  *** Car Rented Successfully! ***\n";
    cout << "  Rental ID     : " << r->getRentalId() << "\n";
    cout << "  Customer      : " << customers.get(ci)->getName() << "\n";
    cout << "  Car           : " << v->getBrand() << " " << v->getModel() << "\n";
    cout << "  Days          : " << days << "\n";
    cout << "  Estimated Cost: Rs. " << cost << "\n";
    pauseScreen();
}

void RentalSystem::returnCar()
{
    printHeader("RETURN A CAR");

    int carid;
    cout << "\n  Enter Car ID to return: ";
    if(!readInt(carid))
        throw InvalidInputException("Car ID must be a number");

    int carIndex = searchCar(carid);
    if(carIndex == -1)
        throw CarNotFoundException("Car ID " + to_string(carid) + " not found");

    Vehicle* v = cars.get(carIndex);
    if(!v->getIsRented())
        throw InvalidInputException("This car is not currently rented");

    int rentalIndex = -1;
    for(int i = 0; i < rentals.getCount(); i++)
    {
        if(rentals.get(i)->getCarId() == carid && !rentals.get(i)->getIsReturned())
        {
            rentalIndex = i;
            break;
        }
    }

    if(rentalIndex == -1)
        throw RentalException("Active rental record not found");

    Rental* r = rentals.get(rentalIndex);

    cout << "  Agreed Days   : " << r->getAgreedDays() << "\n";
    cout << "  Enter Actual Days Used: ";
    int actualDays;
    if(!readInt(actualDays))
        throw InvalidInputException("Actual days must be a number");

    if(actualDays <= 0)
        throw InvalidInputException("Actual days must be greater than 0");

    int extra = actualDays - r->getAgreedDays();
    if(extra < 0) extra = 0;
    r->setExtraDays(extra);

    Car* c = dynamic_cast<Car*>(v);
    float finalBill = r->getTotalCost();
    if(c != nullptr)
        finalBill = calculateBill(*r, *c);

    r->setTotalCost(finalBill);
    r->setIsReturned(true);
    v->setIsRented(false);

    int ci = customers.searchById(r->getCustomerId());
    if(ci != -1)
        customers.get(ci)->addRental(r->getRentalId());

    printDivider();
    cout << "\n  ================================================\n";
    cout << "              RENTAL BILL INVOICE\n";
    cout << "  ================================================\n";
    cout << "  Rental ID     : " << r->getRentalId() << "\n";
    cout << "  Car           : " << v->getBrand() << " " << v->getModel() << "\n";
    cout << "  Agreed Days   : " << r->getAgreedDays() << "\n";
    cout << "  Actual Days   : " << actualDays << "\n";
    if(extra > 0)
    {
        string rateNote = (dynamic_cast<PremiumCar*>(v) != nullptr) ? "2.0x" : "1.5x";
        cout << "  Late Days     : " << extra << " (charged at " << rateNote << " rate)\n";
    }
    cout << "  ------------------------------------------------\n";
    cout << "  TOTAL BILL    : Rs. " << finalBill << "\n";
    cout << "  ================================================\n";
    cout << "\n  *** Car returned successfully! ***\n";
    if(ci != -1)
        cout << "  *** Loyalty Points: " << customers.get(ci)->getLoyaltyPoints() << " pts ***\n";
    pauseScreen();
}

void RentalSystem::displayRevenue() const
{
    printHeader("REVENUE AND EARNINGS REPORT");

    float collected = 0, pending = 0;
    int returned = 0, active = 0;

    for(int i = 0; i < rentals.getCount(); i++)
    {
        Rental* r = rentals.get(i);
        if(r->getIsReturned())
        {
            collected += r->getTotalCost();
            returned++;
        }
        else
        {
            pending += r->getTotalCost();
            active++;
        }
    }

    cout << "\n  Completed Rentals      : " << returned << "\n";
    cout << "  Cash Collected         : Rs. " << collected << "\n";
    printDivider();
    cout << "  Active Rentals         : " << active << "\n";
    cout << "  Pending Revenue        : Rs. " << pending << "\n";
    printDivider();
    cout << "  Combined Total         : Rs. " << collected + pending << "\n";
    pauseScreen();
}

// ==================== FILE HANDLING ====================

void RentalSystem::saveAll() const
{
    ofstream carFile("cars.txt");
    if(!carFile)
        throw RentalException("Error opening cars.txt for saving");

    carFile << cars.getCount() << "\n";
    for(int i = 0; i < cars.getCount(); i++)
    {
        PremiumCar* pc = dynamic_cast<PremiumCar*>(cars.get(i));
        if(pc != nullptr)
            pc->saveToFile(carFile);
        else
        {
            Car* c = dynamic_cast<Car*>(cars.get(i));
            if(c != nullptr)
                c->saveToFile(carFile);
        }
    }
    carFile.close();

    ofstream custFile("customers.txt");
    if(!custFile)
        throw RentalException("Error opening customers.txt for saving");

    custFile << customers.getCount() << "\n";
    for(int i = 0; i < customers.getCount(); i++)
        customers.get(i)->saveToFile(custFile);
    custFile.close();

    ofstream rentFile("rentals.txt");
    if(!rentFile)
        throw RentalException("Error opening rentals.txt for saving");

    rentFile << rentals.getCount() << "\n";
    for(int i = 0; i < rentals.getCount(); i++)
        rentals.get(i)->saveToFile(rentFile);
    rentFile.close();

    cout << "  *** All data saved successfully! ***\n";
}

void RentalSystem::loadAll()
{
    ifstream carFile("cars.txt");
    if(carFile)
    {
        int count;
        carFile >> count;
        for(int i = 0; i < count; i++)
        {
            string type;
            carFile >> type;
            if(type == "CAR")
            {
                Car* c = new Car(0, "", "", 0);
                c->loadFromFile(carFile);
                cars.add(c);
            }
            else if(type == "PREMIUM")
            {
                PremiumCar* pc = new PremiumCar(0, "", "", 0, "", 0);
                pc->loadFromFile(carFile);
                cars.add(pc);
            }
        }
        carFile.close();
    }

    ifstream custFile("customers.txt");
    if(custFile)
    {
        int count;
        custFile >> count;
        for(int i = 0; i < count; i++)
        {
            Customer* c = new Customer(0, "", "", "");
            c->loadFromFile(custFile);
            customers.add(c);
        }
        custFile.close();
    }

    ifstream rentFile("rentals.txt");
    if(rentFile)
    {
        int count;
        rentFile >> count;
        for(int i = 0; i < count; i++)
        {
            Rental* r = new Rental();
            r->loadFromFile(rentFile);
            rentals.add(r);
            if(r->getRentalId() >= nextRentalId)
                nextRentalId = r->getRentalId() + 1;
        }
        rentFile.close();
    }
}

// ==================== MENU ====================

void RentalSystem::displayMenu() const
{
    printMenuHeader(Car::getTotalCars(), customers.getCount(), rentals.getCount());
    cout << "\n";
    cout << "   1.  Add New Car\n";
    cout << "   2.  Display All Cars\n";
    cout << "   3.  Remove Car\n";
    cout << "   4.  Register New Customer\n";
    cout << "   5.  Display All Customers\n";
    cout << "   6.  Search Customer\n";
    cout << "   7.  Remove Customer\n";
    cout << "   8.  Rent a Car\n";
    cout << "   9.  Return a Car\n";
    cout << "   10. Search Car\n";
    cout << "   11. Revenue and Earnings Report\n";
    cout << "   12. Exit\n";
    cout << "\n";
    printDivider();
}

void RentalSystem::run()
{
    loadAll();

    clearScreen();
    vector<string> startLines = {
        "CAR RENTAL MANAGEMENT SYSTEM  |  OOP Edition",
        "Muneeb Uddin  25K-0765",
        "FAST National University  |  CS-1004 OOP",
        "",
        "*** System Started Successfully! ***",
        "",
        "Loaded " + to_string(cars.getCount()) + " cars",
        "Loaded " + to_string(customers.getCount()) + " customers",
        "Loaded " + to_string(rentals.getCount()) + " rental records"
    };
    cout << "\n";
    printBox(startLines);
    pauseScreen();

    int choice;
    while(true)
    {
        displayMenu();
        cout << "  Enter your choice: ";

        if(!readInt(choice))
        {
            cout << "\n  *** Invalid input! Enter a number ***\n";
            pauseScreen();
            continue;
        }

        try
        {
            switch(choice)
            {
                case 1:  addCar(); break;
                case 2:  displayAllCars(); break;
                case 3:  removeCar(); break;
                case 4:  registerCustomer(); break;
                case 5:  displayAllCustomers(); break;
                case 6:  searchCustomerDetails(); break;
                case 7:  removeCustomer(); break;
                case 8:  rentCar(); break;
                case 9:  returnCar(); break;
                case 10: searchCarDetails(); break;
                case 11: displayRevenue(); break;
                case 12:
                    clearScreen();
                    cout << "\n  ============================================================\n";
                    cout << "                      SAVING DATA...\n";
                    cout << "  ============================================================\n\n";
                    saveAll();
                    cout << "\n  Total Cars     : " << cars.getCount() << "\n";
                    cout << "  Total Customers: " << customers.getCount() << "\n";
                    cout << "  Total Rentals  : " << rentals.getCount() << "\n";
                    cout << "\n  ============================================================\n";
                    cout << "                       THANK YOU!\n";
                    cout << "  ============================================================\n";
                    cout << "\n  Developed by : Muneeb Uddin  25K-0765\n";
                    cout << "  Course       : Object Oriented Programming\n";
                    cout << "  Course Code  : CS-1004\n";
                    cout << "  University   : FAST NUCES Karachi\n";
                    cout << "\n  ============================================================\n";
                    pauseScreen();
                    clearScreen();
                    return;
                default:
                    cout << "\n  *** Invalid choice! Enter 1-12 ***\n";
                    pauseScreen();
            }
        }
        catch(RentalException& e)
        {
            cout << "\n  *** Error: " << e.what() << " ***\n";
            pauseScreen();
        }
    }
}
