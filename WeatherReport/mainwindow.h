#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QMenu>
#include <QAction>
#include <QMouseEvent>
#include <QPoint>
#include <QLabel>
#include <qnetworkaccessmanager.h>
#include <QTime>
#include "WeatherTool.h"
#include "weatherdata.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void contextMenuEvent(QContextMenuEvent *menuEvent);
    void mouseMoveEvent(QMouseEvent *event);
    void mousePressEvent(QMouseEvent *event);
    bool eventFilter(QObject *watched, QEvent *event);

private:
    void SetMenuExit();
    void WeatherInfoInit();
    void GetWeatherInfo(QNetworkAccessManager *manager);
    void ParseJson(QByteArray bytes);
    void SetLabelContent();
    void PaintSunRiseSet();
    void PaintCurve();

private slots:
    void ReplayFinished(QNetworkReply *reply);
    void on_searchBt_clicked();
    void on_refreshBt_clicked();

private:
    Ui::MainWindow *ui;
    QMenu *m_pMenu; //添加一个 QMenu 指针，就是右击弹出的那个菜单
    QAction *m_pExitAct; //添加一个 QAction，就是退出的那个 QAction
    QPoint mPos;

private:
    QList<QLabel *> forecast_week_list; //星期
    QList<QLabel *> forecast_date_list; //日期
    QList<QLabel *> forecast_aqi_list; //天气指数
    QList<QLabel *> forecast_type_list; //天气
    QList<QLabel *> forecast_typeIco_list; //天气图标
    QList<QLabel *> forecast_high_list; //高温
    QList<QLabel *> forecast_low_list; //低温

private:
    QString url; //接口链接
    QString city; //访问的城市
    QString cityTmp;
    WeatherTool tool;
    QNetworkAccessManager *manager;
    Today today;
    Forecast forecast[6];
    QTimer *sunTimer;

    static const QPoint sun[2];
    static const QRect sunRizeSet[2];
    static const QRect rect[2];
};
#endif // MAINWINDOW_H
