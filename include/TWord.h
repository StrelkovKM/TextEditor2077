#pragma once
#include "TLetter.h"
#include <string>

class TWord
{
public:
    TWord* previous = nullptr;
    TWord* next = nullptr;
    TLetter* firstletter = nullptr;
    std::string ToString() const;
    void AddLetter(char c);
};