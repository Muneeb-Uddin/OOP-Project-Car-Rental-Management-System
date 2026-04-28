#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

// abstract base class for Customer
class Person
{
protected:
    int id;
    string name;
    string phone;
    string address;

public:
    Person(int id, string name, string phone, string address)
        : id(id), name(name), phone(phone), address(address) {}

    virtual void displayInfo() const = 0;
    virtual ~Person() {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getAddress() const { return address; }
    void setPhone(string p) { phone = p; }
    void setAddress(string a) { address = a; }
};

#endif
