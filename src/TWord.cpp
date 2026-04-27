#include "TWord.h"

TWord::TWord(const std::string_view word)
{
for (char c : word) 
    {
        TLetter* newNode = new TLetter(c);
        
        if (!firstletter) {
            firstletter = newNode;
            lastletter = newNode;
        } 
        else 
        {
            newNode->previous = lastletter;
            lastletter->next = newNode;
            lastletter = newNode;
        }
    }
}

TWord::~TWord()
{
    TLetter* current = firstletter;
    while (current) 
    {
        TLetter* nextNode = current->next;
        delete current; 
        current = nextNode;
    }
    firstletter = nullptr;
    lastletter = nullptr;
}

std::string TWord::ToString() const
{
    std::string result = "";
    TLetter* current = firstletter;
    while (current != nullptr) 
    {
        result += current->getLetter(); 
        current = current->next;
    }
    return result;
}


void TWord::AddLetter(char c) 
{
    TLetter* newLetter = new TLetter(c);
    if (firstletter == nullptr)
        firstletter = newLetter;
    else
    {
        TLetter* current = firstletter;
        while (current->next != nullptr) 
            current = current->next;
        current->next = newLetter;
        newLetter->previous = current;
    }
}