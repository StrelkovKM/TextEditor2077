#include "TWord.h"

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