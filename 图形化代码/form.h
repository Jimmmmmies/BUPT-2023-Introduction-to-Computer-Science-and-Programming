#ifndef FORM_H
#define FORM_H

#include <QWidget>
#include <QPainter>
#include<QMouseEvent>
#include <QPoint>
#include <QScrollArea>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QLCDNumber>
#include <QDateTime>
#include <QString>
#include <QSoundEffect>
#include "orderhandler.h"

namespace Ui {
class form;
}

class form : public QWidget
{
    Q_OBJECT

public:
    explicit form(QWidget *parent = nullptr);
    ~form();
    void paintEvent(QPaintEvent * event);
    void mouseMoveEvent(QMouseEvent *et);//移动
    void mousePressEvent(QMouseEvent *et);//放下
    void mouseReleasedEvent(QMouseEvent * et);//释放

protected:
    QPoint M_mousepoint;
    QPoint movepoint;
    bool mousepress;

private:
    QScrollArea *scrollarea;
    QWidget *scrollwidget;
    QGridLayout *gridlayout;
    QSoundEffect *player;

private slots:
    void orderbuttonclicked(const QString &name);
    void running();
    void start_running();
    void speedup();
    void on_speedup_clicked();
    void on_pushButton_2_clicked();
    int searchdishindex(QString &name);
    int searchcomboindex(QString &name);
    void readfiledish();
    void readfilecombo();
    void updatecap(int t);
    char *timetostring(int t);
    void processhandler();
    void on_remain_clicked();
    void on_finish_clicked();
    void on_pushButton_clicked();
    void init();

public:
    Ui::form *ui;
    QTimer *tmr; // 类的成员变量
    quint8 hour;
    quint8 minute;
    quint8 second;
    int current_time;
    int w = 0;                     // 记录餐厅当前未完成的订单数量
    int w1, w2;             // 订单数，停止接单阈值1和重新接单阈值2
    int listindex = 1;
    int switch_on = 1;
    int switch_flag = 0;    // switch_on等于1时系统打开，等于零时系统关闭，switch_flag为系统开闭的标志，为1时系统可以打开
    struct incompletelist* head = (struct incompletelist*)malloc(sizeof(struct incompletelist));
    struct incompletelist* p = NULL;
    struct incompletelist* q = NULL;
    struct incompletelist* currentptr = NULL;
};
#endif // FORM_H
