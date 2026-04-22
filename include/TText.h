#pragma once
#include "TParagraph.h"
#include "IListHandler.h"
#include "FileListHandler.h"
#include "IParser.h"
#include "ParserTxt.h"

class TText
{
public:
    TParagraph* firstparagraph = nullptr;

    TParagraph* currentParagraph = nullptr;
    TWord* currentWord = nullptr;
    TLetter* currentLetter = nullptr;

    TText(const std::string& filepath);
    void Reset(); 
    bool GoNextLetter(); 
    bool GoNextWord();  

    bool FindWord(const std::string& searchWord); 
};