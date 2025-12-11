#include "chatclient.h"
#include "ui_chatclient.h"
// 新增：包含布局和大小策略头文件
#include <QVBoxLayout>
#include <QSizePolicy>

ChatClient::ChatClient(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ChatClient)
{
    ui->setupUi(this);

    // ========== 关键修复：适配QMainWindow的布局 ==========
    // 1. 创建QMainWindow的中心窗口（必须！QMainWindow的布局要放在这里）
    QWidget *centralWidget = new QWidget(this);
    this->setCentralWidget(centralWidget);

    // 2. 将UI的verticalLayout重新绑定到中心窗口（原UI的布局是给QWidget设计的）
    QVBoxLayout *mainLayout = ui->verticalLayout;
    mainLayout->setParent(centralWidget); // 更改布局的父对象为中心窗口
    centralWidget->setLayout(mainLayout); // 将布局设置到中心窗口

    // 3. 设置布局边距（避免控件贴边）
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // 4. 设置控件大小策略（强制拉伸，避免堆叠）
    // 消息显示区：水平/垂直都拉伸
    ui->txtMessageDisplay->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // 文件列表区：水平/垂直都拉伸
    ui->listFileList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // 输入框：水平拉伸、垂直固定
    ui->txtMessageInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    // 按钮类控件：固定大小
    ui->btnConnect->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->btnSendMessage->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->btnUploadFile->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->btnGetFileList->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->btnDownloadFile->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    // 5. 设置布局拉伸比例（分配控件空间占比）
    mainLayout->setStretch(0, 3);  // 消息显示区占3份
    mainLayout->setStretch(1, 1);  // 连接配置区占1份
    mainLayout->setStretch(2, 1);  // 消息输入区占1份
    mainLayout->setStretch(3, 2);  // 文件操作区占2份
    mainLayout->setStretch(4, 1);  // 状态提示区占1份
    // 文件操作水平布局：列表占2份，按钮区占1份
    ui->horizontalLayout_File->setStretch(0, 2);
    ui->horizontalLayout_File->setStretch(1, 1);

    // 6. 强制窗口自适应布局并设置初始尺寸
    centralWidget->adjustSize();
    this->resize(700, 550);
}

ChatClient::~ChatClient()
{
    delete ui;
}
