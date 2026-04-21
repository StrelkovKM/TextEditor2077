#pragma once
#include "TLetter.h"

class TWord
{
    public:
    TWord* previous = nullptr;
    TWord* next = nullptr;
    TLetter* firstletter = nullptr;
};