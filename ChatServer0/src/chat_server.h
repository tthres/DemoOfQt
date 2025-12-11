#pragma once

#include <vector>
#include <unordered_map>
#include <memory>
#include <sys/epoll.h>
#include "client.h"
#include "file_manager.h"
#include "protocol.h"

class ChatServer
{
public:
    ChatServer(int port = DEFAULT_PORT);
    ~ChatServer();

    // 启动服务端
    int Start();

private:
    bool InitSocket();
    void HandleNewConnection();
    void HandleClientData(std::shared_ptr<Client> client);
    void PushFileList(int clientFd);
    void CloseClinet(int clientFd);
    void HandleRecvData(std::shared_ptr<Client> client);
    void CleanClientData(std::shared_ptr<Client> client);

    // 客户端消息处理
    void HandleFileUpload(std::shared_ptr<Client> client);
    void HandleChatMsg(std::shared_ptr<Client> client);

    // 广播消息
    void BroadcastChatMsg(std::shared_ptr<Client> client);

    // 主循环
    void RunTask();

private:
    uint16_t                                         _port;                   // 服务端端口
    int                                              _listenFd;               // 监听套接字描述符
    int                                              _epollFd;                // epoll实例描述符
    struct epoll_event                               _events[MAX_CLIENT_NUM]; // epoll事件数组
    std::unordered_map<int, std::shared_ptr<Client>> _clients;                // fd - client
    FileManager                                      _fileManager;
    std::mutex                                       _clientMtx;
};
