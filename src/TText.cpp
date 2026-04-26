#include "TText.h"

TText::TText(const std::string &filepath)
{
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
