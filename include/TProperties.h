#pragma once
#include "TColor.h"
#include <cstdint>


/**
 * 0 - bold
 * 1 - italic
 * 2 - underline
 */
class TProperties
{
    public:
    Color color = Color(0,0,0);
    uint8_t flags = 0;
    uint8_t size = 10;
    uint64_t type = 0;
};