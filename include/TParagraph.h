#pragma once
#include "TWord.h"

class TParagraph
{
    public:
    TParagraph* previous = nullptr;
    TParagraph* next = nullptr;
    TWord* firstword = nullptr;
};