#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    SetMenuExit();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::SetMenuExit()
{
    m_pMenu = new QMenu(this);
    m_pExitAct = new QAction;
    m_pExitAct->setText( u8"退出" );
    m_pExitAct->setIcon(QIcon(":/weatherIco/close.ico"));
    m_pMenu->addAction(m_pExitAct);
    connect(m_pExitAct, &QAction::triggered, this, [](){
        qApp->exit(0);
    });
}

void MainWindow::contextMenuEvent(QContextMenuEvent *menuEvent)
{
    m_pMenu->exec(QCursor::pos());
    menuEvent->accept();
}

/* 窗口移动 */
void MainWindow::mousePressEvent(QMouseEvent *event)
{
    mPos = event->globalPos() - this->pos();
}
void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    this->move(event->globalPos() - mPos);
}
