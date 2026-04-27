#pragma once
#include <iostream>
#include <vector>
#include <random>
#include <cstdint>
#include <algorithm>
#include <memory>
#include <unistd.h>
#include <sys/resource.h>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <sstream>
#include "IParser.h"

/**
 * @struct ISourceConfig
 * @brief Abstract base structure for data source configuration.
 * @details Allows polymorphic passing of configuration parameters (like file paths 
 * or network credentials) to factory methods and clones without breaking the I/O interface.
 */

struct ISourceConfig
{
    virtual ~ISourceConfig() = default; 
};

/**
 * @struct FileConfig
 * @brief Configuration structure for local file system sources.
 * @details Contains the physical file path required to open a local file descriptor.
 */

struct FileConfig : public ISourceConfig
{
    std::string file_path;
    void setFilePath(const std::string new_file_path){file_path = new_file_path;}
    FileConfig() = default;
    FileConfig(const std::string& path) : file_path(path) {}
};

/**
 * @struct S3Config
 * @brief Configuration structure for S3-compatible cloud storage sources.
 * @details Contains all necessary parameters to initialize an AWS S3 Client, 
 * including bucket names, object keys, endpoints, and authentication credentials.
 */
struct S3Config : public ISourceConfig
{
    std::string bucket_name;
    std::string key;
    std::string end_point;
    std::string access_key;
    std::string region;
    std::string secret_key;
    bool use_https;
    void setKey(const std::string new_key){key = new_key;}
    S3Config() = default;

    S3Config(const std::string& end_point_,
             const std::string& access_key_,
             const std::string& secret_key_,
             bool use_https_,
             const std::string& region_,
             const std::string& key_,
             const std::string& bucket_name_)
        :
          bucket_name(bucket_name_),
          key(key_),
          end_point(end_point_),
          access_key(access_key_),
          region(region_),
          secret_key(secret_key_),
          use_https(use_https_)
    {
    }
};

/**
 * @interface IListHandler
 * @brief Abstract base interface defining the contract for all data I/O.
 * * @details This interface hides the complexity of the underlying storage medium 
 * (local disk and cloud storage).
 */
class IListHandler
{
protected:
    std::unique_ptr<IParser> parser;
    Buffer buffer;
public:
    using bou_t = std::vector<std::string_view>;

    IListHandler(const IParser& parser_);
    virtual void openToRead(intmax_t custom_capacity = 0) = 0;
    virtual void openToWrite() = 0;
    virtual void finalize() = 0;
    virtual void cleanApp() = 0;//Deletes file
    virtual bool isDone() = 0;//Returns true if the end of the file has been reached
    virtual std::vector<std::string_view> read() = 0; // Read part of file and splits in strings
    virtual void write(const bou_t &boundaries) = 0;
    /**
     * Returns the quarter of available RAM
     */ 
    std::uintmax_t getMaxCapacity();
    virtual std::uintmax_t getSize() = 0;
    virtual std::string getName() = 0;
    std::string getType();
    virtual std::string getPath() = 0;
    virtual ISourceConfig& getConfig() = 0;
    virtual std::unique_ptr<IListHandler> clone(const ISourceConfig& data) const = 0;

    virtual ~IListHandler() = default;
};
