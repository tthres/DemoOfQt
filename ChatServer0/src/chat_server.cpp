#include "chat_server.h"
#include <iostream>
#include <errno.h>
#include <cstring>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>

ChatServer::ChatServer(int port) : _port(port), _listenFd(-1), _epollFd(-1)
{
}

ChatServer::~ChatServer()
{
    for (auto& [fd, client] : _clients)
    {
        close(fd);
    }
    _clients.clear();

    // 关闭epoll和监听套接字
    if (_epollFd != -1)
    {
        close(_epollFd);
    }
    if (_listenFd != -1)
    {
        close(_listenFd);
    }

    std::cout << "[Server] 服务端已关闭" << std::endl;
}

int ChatServer::Start()
{
    // 初始化socket
    if (!InitSocket())
    {
        return -1;
    }

    // 创建epoll
    _epollFd = epoll_create(0);
    if (_epollFd == -1)
    {
        std::cerr << "[Server] 创建epoll失败：" << strerror(errno) << std::endl;
        close(_listenFd);
        return -2;
    }

    // 将监听socket放到epoll中
    struct epoll_event ev;
    ev.events  = EPOLLIN | EPOLLET; // ET模式
    ev.data.fd = _listenFd;
    if (epoll_ctl(_epollFd, EPOLL_CTL_ADD, _listenFd, &ev) == -1)
    {
        std::cerr << "[Server] epoll添加监听套接字失败：" << strerror(errno) << std::endl;
        close(_epollFd);
        close(_listenFd);
        return -3;
    }

    std::cout << "[Server] 服务端启动成功，等待客户端连接..." << std::endl;

    // 主loop
    RunTask();
    return 0;
}

// 创建socket并开始监听
bool ChatServer::InitSocket()
{
    // 创建监听套接字
    _listenFd = socket(AF_INET, SOCK_STREAM, 0);
    if (_listenFd == -1)
    {
        std::cerr << "[Server] 创建套接字失败：" << strerror(errno) << std::endl;
        return false;
    }

    // 设置端口复用（避免服务端重启时端口占用）
    int opt = 1;
    if (setsockopt(_listenFd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1)
    {
        std::cerr << "[Server] 设置端口复用失败：" << strerror(errno) << std::endl;
        close(_listenFd);
        return false;
    }

    // 设置套接字为非阻塞（epoll默认工作在ET模式，需要非阻塞IO）
    int flags = fcntl(_listenFd, F_GETFL, 0);
    if (fcntl(_listenFd, F_SETFL, flags | O_NONBLOCK) == -1)
    {
        std::cerr << "[Server] 设置非阻塞失败：" << strerror(errno) << std::endl;
        close(_listenFd);
        return false;
    }

    // 绑定端口和IP
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY); // 监听所有网卡
    addr.sin_port        = htons(_port);

    if (bind(_listenFd, (struct sockaddr*) &addr, sizeof(addr)) == -1)
    {
        std::cerr << "[Server] 绑定端口失败：" << strerror(errno) << std::endl;
        close(_listenFd);
        return false;
    }

    // 开始监听（最大等待队列长度10）
    if (listen(_listenFd, 10) == -1)
    {
        std::cerr << "[Server] 监听失败：" << strerror(errno) << std::endl;
        close(_listenFd);
        return false;
    }

    std::cout << "[Server] 套接字初始化成功，监听端口：" << _port << std::endl;
    return true;
}

// 1、设置客户端socket非阻塞 2、添加到epoll 3、推送文件列表
void ChatServer::HandleNewConnection()
{
    struct sockaddr_in clientAddr;
    socklen_t          addrLen = sizeof(clientAddr);

    // 循环接受所有待处理的连接（ET模式需一次性处理完）
    while (true)
    {
        int clientFd = accept(_listenFd, (struct sockaddr*) &clientAddr, &addrLen);
        if (clientFd == -1)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
            {
                // 没有更多连接待处理
                break;
            }
            else
            {
                std::cerr << "[Server] 接受连接失败：" << strerror(errno) << std::endl;
                break;
            }
        }

        // 设置客户端套接字为非阻塞（ET模式要求）
        int flags = fcntl(clientFd, F_GETFL, 0);
        if (fcntl(clientFd, F_SETFL, flags | O_NONBLOCK) == -1)
        {
            std::cerr << "[Server] 设置客户端非阻塞失败：" << strerror(errno) << std::endl;
            close(clientFd);
            continue;
        }

        // 将客户端套接字添加到epoll
        struct epoll_event ev;
        ev.events  = EPOLLIN | EPOLLET;
        ev.data.fd = clientFd;
        if (epoll_ctl(_epollFd, EPOLL_CTL_ADD, clientFd, &ev) == -1)
        {
            std::cerr << "[Server] epoll添加客户端失败：" << strerror(errno) << std::endl;
            close(clientFd);
            continue;
        }

        _clients[clientFd] = std::make_shared<Client>(clientFd);
        char clientIp[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, INET_ADDRSTRLEN);
        uint16_t clientPort = ntohs(clientAddr.sin_port);
        std::cout << "[Server] 新客户端连接：" << clientIp << ":" << clientPort << "（fd=" << clientFd << "）" << std::endl;

        // 推送当前文件列表给新客户端
        PushFileList(clientFd);
    }
}

// 处理客户端上传的文件或聊天数据（非阻塞+ET模式）
void ChatServer::HandleClientData(std::shared_ptr<Client> client)
{
    // 获取客户端IP
    struct sockaddr_in addr;
    socklen_t          len = sizeof(addr);
    getpeername(client->fd, (struct sockaddr*) &addr, &len);
    std::string clientIp = inet_ntoa(addr.sin_addr);

    std::cout << "[Server] 收到数据，客户端fd=" << client->fd << " ip=" << clientIp << std::endl;

    while (true)
    {
        ssize_t n = recv(client->fd, client->buffer.data() + client->recvLen, MAX_BUFFER_SIZE - client->recvLen, 0);
        if (n > 0)
        {
            client->recvLen += n;
            HandleRecvData(client);
        }
        else if (n == 0)
        {
            // 客户端已断开
            CloseClinet(client->fd);
            return;
        }
        else
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
            {
                // 数据已读完
                break;
            }
            CloseClinet(client->fd);
            return;
        }
    }

    return;
}

void ChatServer::PushFileList(int clientFd)
{
}

// 关闭客户端连接并清理资源
void ChatServer::CloseClinet(int clientFd)
{
    epoll_ctl(_epollFd, EPOLL_CTL_DEL, clientFd, nullptr);
    close(clientFd);
    _clients.erase(clientFd);
    std::cout << "[Server] 客户端fd=" << clientFd << " 连接已关闭" << std::endl;
}

// 解析客户端数据
void ChatServer::HandleRecvData(std::shared_ptr<Client> client)
{
    // 解析header
    if (!client->isPraseHeader)
    {
        if (client->recvLen < sizeof(ClientHeader))
        {
            // 收到的头不完整，继续收数据
            return;
        }
        memcpy(&client->header, client->buffer.data(), sizeof(ClientHeader));
        client->isPraseHeader = true;
        // 移动剩余数据到buffer开头
        int remain            = client->recvLen - sizeof(ClientHeader);
        memmove(client->buffer.data(), client->buffer.data() + sizeof(ClientHeader), remain);
        client->recvLen = remain;
        std::cout << "[TLV Head] Type:" << client->header.type << ", Len:" << client->header.len << std::endl;
    }

    // 解析data
    if (client->isPraseHeader)
    {
        switch (client->header.type)
        {
        case MSG_CHAT:
            HandleChatMsg(client);
            break;
        case MSG_FILE_LIST:
            break;
        case MSG_FILE_UPLOAD:
            HandleFileUpload(client);
            break;
        case MSG_FILE_DOWNLOAD:
            break;
        default:
            break;
        }
    }

    // 如果已经收完数据，清空client的数据上下文
    if (client->totalRecvLen == client->header.len)
    {
        CleanClientData(client);
    }
}

void ChatServer::CleanClientData(std::shared_ptr<Client> client)
{
    memset(&client->header, 0, sizeof(ClientHeader));
    client->buffer.reserve(MAX_BUFFER_SIZE);
    client->recvLen       = 0;
    client->isPraseHeader = false;
    client->filePtr       = nullptr;
    client->totalRecvLen  = 0;
}

void ChatServer::HandleFileUpload(std::shared_ptr<Client> client)
{
    // 数据内容为：fileHeader + data
    // 1、首次解析，需要解析拓展头
    if (!client->isPraseFileHeader)
    {
        if (client->recvLen < sizeof(FileHeader))
        {
            // 拓展头不完整，继续等待数据
            return;
        }
        memcpy(&client->fileHeader, client->buffer.data(), sizeof(FileHeader));
        client->isPraseFileHeader = true;

        // 移动剩余数据到buffer开头
        int remain = client->recvLen - sizeof(FileHeader);
        if (remain > 0)
        {
            memmove(client->buffer.data(), client->buffer.data() + sizeof(FileHeader), remain);
        }
        client->recvLen = remain;
        client->totalRecvLen += sizeof(FileHeader);
        std::cout << "[File Upload Header] Name:" << client->fileHeader.fileName << ", FileLen:" << client->fileHeader.fileLen << std::endl;
    }

    // 2、解析完头后，处理文件数据
    if (client->recvLen > 0)
    {
        if (client->filePtr == nullptr)
        {
            std::string fileName(client->fileHeader.fileName);
            client->filePtr = fopen(fileName.c_str(), "wb");
            if (!client->filePtr)
            {
                std::cerr << "[File Upload] Open File Fail:" << fileName << std::endl;
                return;
            }
        }

        // 2. 写入本次接收的文件数据
        size_t writeLen = fwrite(client->buffer.data(), 1, client->recvLen, client->filePtr);
        if (writeLen != client->recvLen)
        {
            std::cerr << "[File Upload] Write Fail FD:" << client->fd << std::endl;
            fclose(client->filePtr);
            client->filePtr = nullptr;
            return;
        }
        fflush(client->filePtr); // 确保数据落盘

        // 3. 累计已接收文件长度
        client->totalRecvLen += client->recvLen;
        std::cout << "[File Upload] FD:" << client->fd << " Recv:" << client->totalRecvLen << "/" << client->header.len
                  << " FileLen:" << client->fileHeader.fileLen << std::endl;

        // 4. 清空本次缓冲区长度（复用缓冲区）
        client->recvLen = 0;
    }
}

void ChatServer::HandleChatMsg(std::shared_ptr<Client> client)
{
    // 将数据发送到所有已连接的客户端
    // 聊天消息：直接处理文本（无扩展头）
    if (client->recvLen > 0)
    {
        std::string chatMsg(client->buffer.data(), client->recvLen);
        std::cout << "[Chat Msg] FD:" << client->fd << ", Content:" << chatMsg << std::endl;
        client->totalMsg += chatMsg;
        // 累计已接收长度
        client->totalRecvLen += client->recvLen;
        // 清空本次接收的缓冲区长度
        client->recvLen = 0;

        if (client->totalRecvLen == client->header.len)
        {
            BroadcastChatMsg(client);
            client->totalRecvLen = 0;
            client->totalMsg.clear();
        }
    }
}

void ChatServer::BroadcastChatMsg(std::shared_ptr<Client> client)
{
    std::lock_guard<std::mutex> lock(_clientMtx); // 加锁保护客户端列表

    // 1. 构造完整的聊天消息包（TLV格式：Header + 消息体）
    ClientHeader chatHeader;
    chatHeader.type = MSG_CHAT;
    chatHeader.len  = client->totalMsg.size();

    // 拼接Header + 消息体
    std::string sendData;
    sendData.append((char*) &chatHeader, sizeof(ClientHeader));
    sendData.append(client->totalMsg);

    // 2. 遍历所有客户端，发送消息
    for (auto& pair : _clients)
    {
        int  clientFd = pair.first;
        auto client   = pair.second;

        // 跳过消息发送方自身
        if (clientFd == client->fd)
            continue;

        // 3. 非阻塞发送（适配ET模式，避免卡死）
        const char* data      = sendData.c_str();
        size_t      totalSend = 0;
        size_t      remain    = sendData.size();

        while (remain > 0)
        {
            ssize_t n = send(clientFd, data + totalSend, remain, MSG_NOSIGNAL); // 忽略SIGPIPE信号
            if (n > 0)
            {
                totalSend += n;
                remain -= n;
            }
            else if (n == -1)
            {
                // 非阻塞发送无数据可发，退出循环（ET模式下等待下次可写事件）
                if (errno == EAGAIN || errno == EWOULDBLOCK)
                {
                    break;
                }
                // 其他错误（如客户端断开），移除该客户端
                std::cerr << "[Broadcast Fail] FD:" << clientFd << ", Error:" << strerror(errno) << std::endl;
                CloseClinet(clientFd);
                close(clientFd);
                break;
            }
        }

        if (remain == 0)
        {
            std::cout << "[Broadcast Success] FD:" << clientFd << ", Msg:" << client->totalMsg << std::endl;
        }
    }
}

void ChatServer::RunTask()
{
    while (true)
    {
        // 等待事件触发（超时时间-1：无限等待）
        int eventNum = epoll_wait(_epollFd, _events, MAX_CLIENT_NUM, -1);
        if (eventNum == -1)
        {
            std::cerr << "[Server] epoll_wait失败：" << strerror(errno) << std::endl;
            continue;
        }

        // 处理所有触发的事件
        for (int i = 0; i < eventNum; ++i)
        {
            int      fd     = _events[i].data.fd;
            uint32_t events = _events[i].events;

            // 监听套接字触发事件：新客户端连接
            if (fd == _listenFd)
            {
                HandleNewConnection();
            }
            else if (events & (EPOLLIN | EPOLLERR | EPOLLHUP)) // 已连接的客户端事件触发
            {
                auto it = _clients.find(fd);
                if (it != _clients.end())
                {
                    HandleClientData(it->second);
                }
            }
        }
    }
}
