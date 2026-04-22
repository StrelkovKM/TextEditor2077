#pragma once
#include <string>
#include <vector>
#include <string_view>
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>

struct Buffer
{
    char *data;
    uintmax_t capacity;
    uintmax_t size;

    Buffer() : data(nullptr), capacity(0), size(0)
    {
    }

    Buffer(uintmax_t capacity_) : capacity(capacity_), size(0)
    {
        data = new char[capacity];
    }

    void reserve(uintmax_t new_capacity)
    {
        if (new_capacity <= capacity)
            return;

        char *new_data = new char[new_capacity];
        if (size > 0 && data != nullptr) 
            std::memmove(new_data, data, size);
        if (data)
            delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

    ~Buffer()
    {
        if (data)
            delete[] data;
        size = 0;
        capacity = 0;
    }
};

class IParser
{
public:
    virtual std::vector<std::string_view> splitBuffer(Buffer& buffer) const = 0;
    virtual bool checkFormat(std::string_view line) const = 0;
    virtual std::string getType() const = 0;
    virtual std::unique_ptr<IParser> clone() const = 0;
};