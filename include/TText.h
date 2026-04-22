#pragma once
#include "TParagraph.h"

class TText
{
public:
    TParagraph* firstparagraph = nullptr;

    TParagraph* currentParagraph = nullptr;
    TWord* currentWord = nullptr;
    TLetter* currentLetter = nullptr;

    void Reset(); 
    bool GoNextLetter(); 
    bool GoNextWord();  

    bool FindWord(const std::string& searchWord); 
};