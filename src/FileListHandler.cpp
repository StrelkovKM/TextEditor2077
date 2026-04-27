#include "FileListHandler.h"

FileListHandler::FileListHandler(const std::string &filepath, const IParser& parser_) : IListHandler(parser_)
{
    file_config = FileConfig(filepath);
}

FileListHandler::FileListHandler(const ISourceConfig& data, const IParser& parser_) : IListHandler(parser_)
{
    try
    {
        const FileConfig& f_config = dynamic_cast<const FileConfig&>(data);
        file_config = f_config;
    }
    catch(const std::exception& e)
    {
        throw std::invalid_argument("Expected FileConfig, but received a different ISourceConfig");
    }
}

void FileListHandler::openToRead(std::intmax_t custom_capacity)
{
    fd.open(file_config.file_path, std::ios::in | std::ios::binary);
    if (!fd.is_open())
    {
        throw std::system_error(errno, std::generic_category(),
        "Failed to open fd to read " + file_config.file_path);
    }
    std::uintmax_t capacity_to_set;
    if (custom_capacity > 0) {
        capacity_to_set = custom_capacity;
    } 
    else 
    {
        capacity_to_set = ((custom_capacity == -1) ? getSize() : getMaxCapacity());
    }

    buffer.reserve(capacity_to_set);
}

void FileListHandler::openToWrite()
{
    fd.open(file_config.file_path, std::ios::binary | std::ios::out | std::ios::trunc);
    if (!fd.is_open())
    {
        throw std::system_error(errno, std::generic_category(),
        "Failed to open fd to write " + file_config.file_path);
    }
}

void FileListHandler::finalize()
{
    fd.clear();
    fd.close();
    if (buffer.data)
    {
        delete[] buffer.data;
        buffer.size = 0;
        buffer.capacity = 0;
        buffer.data = nullptr;
    }
}

void FileListHandler::cleanApp() {
    finalize(); 
    if (std::filesystem::exists(file_config.file_path)) {
        std::filesystem::remove(file_config.file_path);
    }
}

bool FileListHandler::isDone()
{
    return fd.peek() == EOF;
}

std::vector<std::string_view> FileListHandler::read()
{
    if (!fd.is_open())
    {
        throw std::system_error(errno, std::generic_category(),
        "Failed to open fd");
    }

    // Moves the incomplete line to the beginning of the buffer
    if (buffer.size != 0)
        std::copy(buffer.data + buffer.capacity - buffer.size,
            buffer.data + buffer.capacity, buffer.data);

    // Refilling the buffer to its maximum capacity
    std::uintmax_t bytes_to_read = buffer.capacity - buffer.size;
    char *write_ptr = buffer.data + buffer.size;
    fd.read(write_ptr, bytes_to_read);
    buffer.size += static_cast<std::uintmax_t>(fd.gcount());
    size_t end = buffer.size;

    std::vector<std::string_view> boundaries = parser->splitBuffer(buffer);


    
    if (isDone() && buffer.size)
    {
        boundaries.emplace_back(buffer.data + end - buffer.size, buffer.size);
        buffer.size = 0;
    }

    return boundaries;
}

FileConfig& FileListHandler::getConfig()
{
    return file_config;
}

std::uintmax_t FileListHandler::getSize()
{
    std::fstream file(file_config.file_path, std::ios::binary | std::ios::in);
    if (!file.is_open())
    {
        throw std::system_error(errno, std::generic_category(), 
        "Failed to open " + file_config.file_path);
    }
    std::uintmax_t original_position = file.tellg();
    file.seekg(0, std::ios::end);
    std::uintmax_t size_of_file = file.tellg();
    file.seekg(original_position, std::ios::beg);
    return size_of_file;
}

void FileListHandler::write(const bou_t &boundaries)
{
    if (boundaries.empty())
        return;

    size_t total_size = 0;
    for (const auto &str : boundaries)
        total_size += str.size() + 1;

    write_buffer.reserve(total_size);

    for (const auto &str : boundaries)
    {
        if(parser->checkFormat(str))
        {
            write_buffer.append(str);
            write_buffer.push_back('\n');
        }
        else
        {
            throw std::invalid_argument("Boundary format is invalid according to the parser's rules.");
        }
    }
    fd.write(write_buffer.data(), write_buffer.size());
    write_buffer.clear();
}

std::string FileListHandler::getName()
{
    size_t last_slash = file_config.file_path.rfind('/');
    size_t start = (last_slash == std::string::npos) ? 0 : last_slash + 1;
    size_t last_point = file_config.file_path.rfind('.');

    if (last_point == std::string::npos || last_point < start)
        return file_config.file_path.substr(start);

    return file_config.file_path.substr(start, last_point - start);
}

std::string FileListHandler::getPath()
{
    return file_config.file_path;
}

std::unique_ptr<IListHandler> FileListHandler::clone(const ISourceConfig &data) const
{
    return std::make_unique<FileListHandler>(data, *parser);
}
