#include "TText.h"

TText::TText(const std::string &filepath)
{
    if (filepath.empty()) {
        firstparagraph = nullptr;
        lastparagraph = nullptr;
        return;
    }

    TParagraph* current = firstparagraph;
    FileListHandler input(filepath, ParserTxt());
    input.openToRead();
    while(input.isDone())
    {
        std::vector<std::string_view> paragraphs = input.read();
        for (const auto& p_view : paragraphs)
        {
            TParagraph* newNode = new TParagraph(p_view);

            if (!firstparagraph) {
                firstparagraph = newNode;
                lastparagraph = newNode;
            } else {
                newNode->previous = lastparagraph;
                lastparagraph->next = newNode;
                lastparagraph = newNode;
            }
        }
    }
    input.finalize();
}

TText::~TText()
{
    TParagraph* current = firstparagraph;
    while (current) 
    {
        TParagraph* nextNode = current->next;
        delete current; 
        current = nextNode;
    }
    firstparagraph = nullptr;
    lastparagraph = nullptr;
}

TTextIterator TText::begin() const
{
    TParagraph* currP = firstparagraph;
    while (currP) {
        TWord* currW = currP->firstword;
        while (currW) {
            TLetter* currL = currW->firstletter;
            if (currL) return TTextIterator(currP, currW, currL);
            currW = currW->next;
        }
        currP = currP->next;
    }
    return TTextIterator(nullptr, nullptr, nullptr);
}

bool TText::FindWord(const std::string& searchWord) const
{
    TWord* lastCheckedWord = nullptr;

    for (TTextIterator it = begin(); it; ++it) 
    {
        TWord* currentWord = it.GetWord();

        if (currentWord != nullptr && currentWord != lastCheckedWord) 
        {
            if (currentWord->ToString() == searchWord) {
                return true; 
            }
            lastCheckedWord = currentWord;
        }
    }
    
    return false; 
}

std::vector<int> ComputePrefixFunction(const std::string& pattern) {
    int m = pattern.length();
    std::vector<int> pi(m, 0);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

bool TText::FindSubstringKMP(const std::string& searchWord) const 
{
    if (searchWord.empty()) return false;
    
    std::vector<int> pi = ComputePrefixFunction(searchWord);
    int j = 0; 
    
    for (TTextIterator it = begin(); it; ++it) 
    {
        char currentChar = it->getLetter();
        
        while (j > 0 && currentChar != searchWord[j]) {
            j = pi[j - 1];
        }
        
        if (currentChar == searchWord[j]) {
            j++;
        }
        
        if (j == searchWord.length()) {
            return true;
        }
    }
    
    return false;
}
