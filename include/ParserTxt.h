#pragma once
#include "IParser.h"

class ParserTxt : public IParser
{
public:
    std::vector<std::string_view> splitBuffer(Buffer& buffer) const;
    bool checkFormat(std::string_view line) const;
    std::string getType() const;
    std::unique_ptr<IParser> clone() const;
};