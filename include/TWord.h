#pragma once
#include "TLetter.h"
#include <string>

class TWord
{
public:
    TWord* previous = nullptr;
    TWord* next = nullptr;
    TLetter* firstletter = nullptr;
    TLetter* lastletter = nullptr;
    TWord(const std::string_view word);
    ~TWord();
    std::string ToString() const;
    void AddLetter(char c);
};