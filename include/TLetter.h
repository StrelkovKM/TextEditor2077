#pragma once 
#include "TProperties.h"

class TLetter
{
    public:
    TLetter* previous = nullptr;
    TLetter* next = nullptr;
    TProperties properties;
    char getLetter();
    void setBold();
    void setItalic();
    void setUnderlined();
    void setColor(Color color);
    void setColor(char r, char g, char b);
    void setSize(uint8_t size);
    void unplugBold();
    void unplugItalic();
    void unplugUnderlined();
    TLetter(char letter, TProperties properties = TProperties());
    ~TLetter() = default;
    private:
    char letter;
};