#include "ParserTxt.h"
#include <algorithm>

std::vector<std::string_view> ParserTxt::splitBuffer(Buffer &buffer) const
{
    std::vector<std::string_view> boundaries;
    if (buffer.size == 0)
    {
        throw std::invalid_argument("Buffer is empty");
    }

    char *start = buffer.data;
    char *end = buffer.data + buffer.size;
    char *it = start;

    while (it < end)
    {
        if (*it == '\n')
        {
            boundaries.emplace_back(start, it - start);
            start = it + 1;
        }
        ++it;
    }

    // Storing the length of the trailing incomplete line
    buffer.size = static_cast<std::uintmax_t>(end - start);

    return boundaries;
}

bool ParserTxt::checkFormat(std::string_view line) const
{
    return std::find(line.begin(), line.end(), '\n') == line.end();
}

std::string ParserTxt::getType() const
{
    return ".txt";
}

std::unique_ptr<IParser> ParserTxt::clone() const
{
    return std::make_unique<ParserTxt>(*this);
}
