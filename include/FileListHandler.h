#pragma once
#include <string>
#include <cstring>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <limits>

#include "IListHandler.h"

/**
 * @class FileListHandler
 * @brief Handles buffered read and write operations for local files.
 *
 * Processes large files in chunks to minimize memory consumption, 
 * using an injected parser to extract string boundaries.
 */
class FileListHandler : public IListHandler
{
protected:
    FileConfig file_config;
    std::fstream fd;
    std::string write_buffer; // Buffer for write performance optimization
public:
    FileListHandler(const std::string &filepath, const IParser& parser_);
    FileListHandler(const ISourceConfig& data, const IParser& parser_);
    void openToRead(std::intmax_t custom_capacity = 0);
    void openToWrite();
    /**
     * Clears the flags, closes @param fd and delete @param buffer
     */
    void finalize() override;
    void cleanApp() override;
    bool isDone();
    std::vector<std::string_view> read();
    void write(const bou_t &boundaries);
    FileConfig& getConfig() override;

    std::uintmax_t getSize();
    std::string getName();
    std::string getPath();
    std::unique_ptr<IListHandler> clone(const ISourceConfig& data) const;

    virtual ~FileListHandler() = default;
};