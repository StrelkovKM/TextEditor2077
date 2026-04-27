#pragma once
#include "TWord.h"
#include <vector>
class TParagraph
{
    public:
    TParagraph* previous = nullptr;
    TParagraph* next = nullptr;
    TWord* firstword = nullptr;
    TWord* lastword = nullptr;

    TParagraph(const std::string_view& string);
    ~TParagraph();
};