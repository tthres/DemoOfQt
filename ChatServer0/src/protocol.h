#pragma once

// 协议格式：消息类型(1字节) + 数据长度(4字节，大端) + 数据内容
const int MSG_TYPE_LEN = 1;
const int DATA_LEN_LEN = 4;
const int HEADER_LEN   = MSG_TYPE_LEN + DATA_LEN_LEN; // 协议头总长度

// 最大缓冲区大小（处理大文件分片）
const int      MAX_BUFFER_SIZE   = 4096;
// 最大客户端连接数
const int      MAX_CLIENT_NUM    = 1024;
// 默认服务端端口
const int      DEFAULT_PORT      = 8888;
// 最大文件名长度
const uint32_t MAX_FILE_NAME_LEN = 64;