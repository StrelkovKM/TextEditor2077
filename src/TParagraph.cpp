#include "TParagraph.h"

std::vector<std::string_view> split_to_views(std::string_view str) 
{
    std::vector<std::string_view> result;
    
    size_t start = str.find_first_not_of(' ');
    while (start != std::string_view::npos) 
    {
        size_t end = str.find_first_of(' ', start);
        result.emplace_back(str.substr(start, end - start));
        start = str.find_first_not_of(' ', end);
    }
    
    return result;
}

TParagraph::TParagraph(const std::string_view &string)
{
    std::vector<std::string_view> words = split_to_views(string);

    for (const auto& w_view : words)
    {
        TWord* newNode = new TWord(w_view);

        if (!firstword) {
            firstword = newNode;
            lastword = newNode;
        } else {
            newNode->previous = lastword;
            lastword->next = newNode;
            lastword = newNode;
        }
    }
}

TParagraph::~TParagraph()
{
    TWord* current = firstword;
    while (current) 
    {
        TWord* nextNode = current->next;
        delete current; 
        current = nextNode;
    }
    firstword = nullptr;
    lastword = nullptr;
}
