#pragma once
#include "TParagraph.h"
#include "IListHandler.h"
#include "FileListHandler.h"
#include "IParser.h"
#include "ParserTxt.h"
#include "TTextIterator.h"

class TText
{
public:
    TParagraph* firstparagraph = nullptr;
    TParagraph* lastparagraph = nullptr;

    TText(const std::string& filepath);
    ~TText();
    TTextIterator begin() const ;

    TTextIterator end() const {
        return TTextIterator(nullptr, nullptr, nullptr);
    }
    TTextIterator deleteLetter(TTextIterator& letter);
    void LoadFromFile(const std::string& filename);
    void DeleteByteAt(int targetOffset);
    void SaveToFile(const std::string& filename);
    void AddChar(char c);
    bool FindWord(const std::string& searchWord) const;
    bool FindSubstringKMP(const std::string& searchWord) const;
};