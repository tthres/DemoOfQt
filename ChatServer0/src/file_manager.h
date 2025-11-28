#pragma once

#include <string>
#include <vector>
#include <mutex>

class FileManager
{
public:
    FileManager();
    ~FileManager() = default;

    FileManager(const FileManager&)            = delete;
    FileManager& operator=(const FileManager&) = delete;

    bool                     SaveFile(const std::string& fileName, const char* data, long long dataLen);
    bool                     ReadFile(const std::string& fileName, std::vector<char>& data, long long& fileSize);
    std::vector<std::string> GetFileLists();

private:
    std::string _fileDir;
    std::mutex  _mutex;
};