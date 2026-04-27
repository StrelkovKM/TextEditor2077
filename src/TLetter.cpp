#include "TLetter.h"

char TLetter::getLetter()
{
    return letter;
}

void TLetter::setBold()
{
    properties.flags |= 1;
}

void TLetter::setItalic()
{
    properties.flags |= 1<<1;
}

void TLetter::setUnderlined()
{
    properties.flags |= 1<<2;
}

void TLetter::setColor(Color color)
{
    properties.color = color;
}

void TLetter::setColor(char r, char g, char b)
{
    properties.color = Color(r,g,b);
}

void TLetter::setSize(uint8_t size)
{
    properties.size = size;
}

void TLetter::unplugBold()
{
    properties.flags &= (255-1);
}

void TLetter::unplugItalic()
{
    properties.flags &= (255-(1<<1));
}

void TLetter::unplugUnderlined()
{
    properties.flags &= (255-(1<<2));
}

TLetter::TLetter(char letter, TProperties properties):
letter(letter), properties(properties)
{
}
