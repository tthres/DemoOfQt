#include "file_manager.h"
#include <fstream>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

FileManager::FileManager()
{
    _fileDir = fs::current_path().string() + "/files/";

    if (!fs::exists(_fileDir))
    {
        if (!fs::create_directory(_fileDir))
        {
            std::cerr << "[FileManager] 创建文件目录失败：" << _fileDir << std::endl;
        }
        else
        {
            std::cout << "[FileManager] 文件目录创建成功：" << _fileDir << std::endl;
        }
    }
    else
    {
        std::cout << "[FileManager] 文件目录：" << _fileDir << std::endl;
    }
}

bool FileManager::SaveFile(const std::string& fileName, const char* data, long long dataLen)
{
    std::lock_guard<std::mutex> lock(_mutex);

    // 拼接完整文件路径
    std::string filePath = _fileDir + fileName;

    // 打开文件
    std::ofstream file(filePath, std::ios::binary | std::ios::trunc);
    if (!file.is_open())
    {
        std::cerr << "[FileManager] 打开文件失败：" << filePath << std::endl;
        return false;
    }

    file.write(data, dataLen);
    file.close();

    std::cout << "[FileManager] 文件保存成功：" << fileName << "（大小：" << dataLen << "字节）" << std::endl;
    return true;
}

bool FileManager::ReadFile(const std::string& fileName, std::vector<char>& data, long long& fileSize)
{
    std::lock_guard<std::mutex> lock(_mutex);

    std::string filePath = _fileDir + fileName;
    if (!fs::exists(filePath) || !fs::is_regular_file(filePath))
    {
        std::cerr << "[FileManager] 文件不存在：" << filePath << std::endl;
        return false;
    }

    // 获取文件大小
    fileSize = fs::file_size(filePath);
    data.resize(fileSize);

    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open())
    {
        std::cerr << "[FileManager] 打开文件失败：" << filePath << std::endl;
        return false;
    }

    file.read(data.data(), fileSize);
    file.close();

    std::cout << "[FileManager] 文件读取成功：" << fileName << "（大小：" << fileSize << "字节）" << std::endl;
    return true;
}

std::vector<std::string> FileManager::GetFileLists()
{
    std::lock_guard<std::mutex> lock(_mutex);
    std::vector<std::string>    fileList;

    try
    {
        for (const auto& entry : fs::directory_iterator(_fileDir))
        {
            if (entry.is_regular_file())
            {
                fileList.push_back(entry.path().filename().string());
            }
        }
    }
    catch (const fs::filesystem_error& e)
    {
        std::cerr << "[FileManager] 获取文件列表失败：" << e.what() << std::endl;
    }

    return fileList;
}
