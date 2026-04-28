#ifndef STRINGUTILS_H
#define STRINGUTILS_H

#include <string>
#include <cctype>
using namespace std;

// converts a string to lowercase for case insensitive searching
static inline string toLower(string str)
{
    for(char& c : str)
        c = tolower(c);
    return str;
}

#endif
