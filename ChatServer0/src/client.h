#pragma once

#include <cstdint>
#include <cstring>
#include <vector>
#include <string>
#include "protocol.h"

// 客户端消息类型
enum ClientMsgType
{
    MSG_CHAT          = 0, // 聊天消息
    MSG_FILE_LIST     = 1, // 文件列表更新
    MSG_FILE_UPLOAD   = 2, // 文件上传请求
    MSG_FILE_DOWNLOAD = 3, // 文件下载请求
};

struct ClientHeader
{
    ClientMsgType type;
    uint32_t      len; // 客户端发来的消息长度
};

// 拓展头，仅上传文件和下载文件时有用
struct FileHeader
{
    char     fileName[MAX_FILE_NAME_LEN];
    uint32_t fileLen;
};

// 客户端连接信息结构体
struct Client
{
    int               fd;            // 客户端套接字描述符
    ClientHeader      header;        // 头
    std::vector<char> buffer;        // 数据缓冲区（存储单次读取到的数据）
    uint32_t          recvLen;       // 当前缓冲区已经收到的数据长度
    bool              isPraseHeader; // 是否已经解析完头部
    uint32_t          totalRecvLen;  // 已累计的完整数据字节数（判断是否达到 header.len）
    std::string       totalMsg;      // 收到的聊天数据

    // 文件相关
    FILE*      filePtr; // 累计文件数据（直接写入文件，不占内存）
    FileHeader fileHeader;
    bool       isPraseFileHeader;

    Client(int fd) : fd(fd), recvLen(0), isPraseHeader(false), totalRecvLen(0), filePtr(nullptr), isPraseFileHeader(false)
    {
        buffer.reserve(MAX_BUFFER_SIZE);
        memset(&header, 0, sizeof(ClientHeader));
        memset(&fileHeader, 0, sizeof(FileHeader));
    }
};