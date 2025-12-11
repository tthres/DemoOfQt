#ifndef CHATCLIENT_H
#define CHATCLIENT_H

// 注意：QMainWindow需要包含这个头文件
#include <QMainWindow>
// 移除暂时不用的网络相关头文件（只保布局）
// #include <QTcpSocket>
// #include <QHostAddress>
// #include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui { class ChatClient; }
QT_END_NAMESPACE

// 继承QMainWindow（和你代码一致）
class ChatClient : public QMainWindow
{
    Q_OBJECT

public:
    ChatClient(QWidget *parent = nullptr);
    ~ChatClient();

private:
    Ui::ChatClient *ui;
    // 暂时注释网络相关成员（只保布局）
    // QTcpSocket *tcpSocket;
};
#endif // CHATCLIENT_H
