#include "TText.h"

void TText::Reset() 
{
    currentParagraph = firstparagraph;
    if (currentParagraph != nullptr) 
    {
        currentWord = currentParagraph->firstword;
        if (currentWord != nullptr) 
            currentLetter = currentWord->firstletter;
        else 
            currentLetter = nullptr;
    } 
    else 
    {
        currentWord = nullptr;
        currentLetter = nullptr;
    }
}

bool TText::GoNextLetter() 
{
    if (currentLetter != nullptr && currentLetter->next != nullptr)
    {
        currentLetter = currentLetter->next;
        return true;
    }
    return GoNextWord();
}
bool TText::GoNextWord() 
{
    if (currentWord != nullptr && currentWord->next != nullptr) 
    {
        currentWord = currentWord->next;
        currentLetter = currentWord->firstletter;
        return true;
    }
    

    if (currentParagraph != nullptr && currentParagraph->next != nullptr) 
    {
        currentParagraph = currentParagraph->next;
        currentWord = currentParagraph->firstword;
        if (currentWord != nullptr) 
        {
            currentLetter = currentWord->firstletter;
            return true;
        }
    }

    return false; 
}

bool TText::FindWord(const std::string& searchWord)
{
    Reset(); 
    
    while (currentWord != nullptr) 
    {
        if (currentWord->ToString() == searchWord)
            return true; 
        if (!GoNextWord())
            break;
    }
    
    return false; 
}
