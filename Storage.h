#ifndef STORAGE_H
#define STORAGE_H

#include <vector>
#include <string>
#include "Exceptions.h"
#include "StringUtils.h"
using namespace std;

// template class - replaces fixed arrays, T can be Vehicle, Customer, or Rental
template <typename T>
class Storage
{
private:
    vector<T*> items; // pointers so polymorphism works for Car/PremiumCar

public:
    ~Storage()
    {
        for(auto item : items)
            delete item;
        items.clear();
    }

    void add(T* item) { items.push_back(item); }

    void remove(int index)
    {
        if(index < 0 || index >= (int)items.size())
            throw InvalidInputException("Invalid index for removal");
        delete items[index];
        items.erase(items.begin() + index);
    }

    T* get(int index) const
    {
        if(index < 0 || index >= (int)items.size())
            throw InvalidInputException("Invalid index");
        return items[index];
    }

    int getCount() const { return items.size(); }
    bool isEmpty() const { return items.empty(); }

    int searchById(int id) const
    {
        for(int i = 0; i < (int)items.size(); i++)
            if(items[i]->getId() == id)
                return i;
        return -1;
    }

    // case insensitive search using .find()
    int searchByBrand(const string& brand) const
    {
        string keyword = toLower(brand);
        for(int i = 0; i < (int)items.size(); i++)
            if(toLower(items[i]->getBrand()).find(keyword) != string::npos)
                return i;
        return -1;
    }

    int searchByModel(const string& model) const
    {
        string keyword = toLower(model);
        for(int i = 0; i < (int)items.size(); i++)
            if(toLower(items[i]->getModel()).find(keyword) != string::npos)
                return i;
        return -1;
    }
};

#endif
