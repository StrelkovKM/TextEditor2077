#include "IListHandler.h"

IListHandler::IListHandler(const IParser& parser_) : parser(parser_.clone())
{
}

std::uintmax_t IListHandler::getMaxCapacity()
{
    std::uintmax_t capacity_of_buffer = 0;
    std::ifstream mem_info("/proc/meminfo");
    if (!mem_info.is_open())
    {
        throw std::system_error(errno, std::generic_category(),
        "Failed to open /proc/meminfo");
    }

    std::string line;
    std::string key, unit;
    size_t value;
    std::istringstream iss;

    while (std::getline(mem_info, line))
    {
        iss.clear();
        iss.str(line);
        iss >> key >> value >> unit;
        if (key == "MemAvailable:")
        {
            capacity_of_buffer = value * 1024 / 4;
            return capacity_of_buffer;
        }
    }
    return capacity_of_buffer;
}

std::string IListHandler::getType()
{
    return parser->getType();
}
