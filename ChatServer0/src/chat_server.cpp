#include "chat_server.h"
#include <iostream>
#include <errno.h>
#include <cstring>
#include <arpa/inet.h>
#include <fcntl.h>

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

    return 0;
}

bool ChatServer::InitSocket()
{
    return false;
}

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

        // 创建客户端实例并加入连接映射
        _clients[clientFd] = std::make_shared<Client>(clientFd);

        // 打印客户端信息
        char clientIp[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, INET_ADDRSTRLEN);
        uint16_t clientPort = ntohs(clientAddr.sin_port);
        std::cout << "[Server] 新客户端连接：" << clientIp << ":" << clientPort << "（fd=" << clientFd << "）" << std::endl;

        // 推送当前文件列表给新客户端
        PushFileList(clientFd);
    }
}

void ChatServer::HandleClientData(std::shared_ptr<Client> client)
{
}

void ChatServer::PushFileList(int clientFd)
{
}
