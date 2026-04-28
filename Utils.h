#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <cstdlib>
#include <conio.h>
#include "StringUtils.h"
using namespace std;

static inline void clearBuffer()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static inline void pauseScreen()
{
    cout << "\nPress any key to continue...";
    getch();
}

static inline void clearScreen()
{
    system("cls");
}

static inline bool readInt(int& value)
{
    if(!(cin >> value))
    {
        clearBuffer();
        return false;
    }
    clearBuffer();
    return true;
}

static inline bool readFloat(float& value)
{
    if(!(cin >> value))
    {
        clearBuffer();
        return false;
    }
    clearBuffer();
    return true;
}

static inline bool readString(string& value)
{
    if(cin.peek() == '\n')
        cin.ignore();
    getline(cin, value);
    if(value.empty())
        return false;
    return true;
}

static inline string makeBorder(int width, char ch = '=')
{
    return "  " + string(width, ch);
}

static inline string centerText(const string& text, int width)
{
    int padding = (width - (int)text.length()) / 2;
    if(padding < 0) padding = 0;
    return string(padding, ' ') + text;
}

static inline void printHeader(const string& title)
{
    clearScreen();
    string line1 = "CAR RENTAL MANAGEMENT SYSTEM  |  OOP Edition";
    string line2 = "Muneeb Uddin  25K-0765";
    int borderWidth = 80;
    string border  = makeBorder(borderWidth, '=');
    string divider = makeBorder(borderWidth, '-');
    cout << "\n";
    cout << border << "\n";
    cout << "  " << centerText(line1, borderWidth) << "\n";
    cout << "  " << centerText(line2, borderWidth) << "\n";
    cout << border << "\n";
    cout << "\n";
    cout << "  >> " << title << "\n";
    cout << divider << "\n";
}

static inline void printDivider()
{
    cout << makeBorder(80, '-') << "\n";
}

static inline void printBox(const vector<string>& lines)
{
    string divider = makeBorder(80, '-');
    cout << divider << "\n";
    for(auto& line : lines)
        cout << "  " << line << "\n";
    cout << divider << "\n";
}

static inline void printMenuHeader(int cars, int customers, int rentals)
{
    clearScreen();
    string line1 = "CAR RENTAL MANAGEMENT SYSTEM  |  OOP Edition";
    string line2 = "Muneeb Uddin  25K-0765";
    string stats = "Cars: " + to_string(cars) + "   |   Customers: " + to_string(customers) + "   |   Rentals: " + to_string(rentals);
    int borderWidth = 80;
    string border = makeBorder(borderWidth, '=');
    cout << "\n";
    cout << border << "\n";
    cout << "  " << centerText(line1, borderWidth) << "\n";
    cout << "  " << centerText(line2, borderWidth) << "\n";
    cout << border << "\n";
    cout << "  " << centerText(stats, borderWidth) << "\n";
    cout << border << "\n";
}

#endif
