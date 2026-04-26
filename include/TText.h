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
    TParagraph* lastparagraph = nullptr;

    TText(const std::string& filepath);
    ~TText();
    void Reset(); 
    bool GoNextLetter(); 
    bool GoNextWord();  

    bool FindWord(const std::string& searchWord); 
};