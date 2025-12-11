#include <iostream>
#include "chat_server.h"

using namespace std;

int main(int argc, char* argv[])
{
    // 创建并启动服务端
    ChatServer server;
    if (!server.Start())
    {
        std::cerr << "服务端启动失败" << std::endl;
        return 1;
    }

    return 0;
}