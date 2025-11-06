#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenu>
#include <QAction>
#include <QMouseEvent>
#include <QPoint>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void contextMenuEvent(QContextMenuEvent *menuEvent);
    void mouseMoveEvent(QMouseEvent *event);
    void mousePressEvent(QMouseEvent *event);

private:
    void SetMenuExit();

private:
    Ui::MainWindow *ui;
    QMenu *m_pMenu; //添加一个 QMenu 指针，就是右击弹出的那个菜单
    QAction *m_pExitAct; //添加一个 QAction，就是退出的那个 QAction
    QPoint mPos;
};
#endif // MAINWINDOW_H
