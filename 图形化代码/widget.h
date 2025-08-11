#ifndef WIDGET_H
#define WIDGET_H
#include "form.h"

#include <QWidget>
#include <QPainter>
#include<QMouseEvent>
#include <QPoint>
#include<QLabel>
#include<QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    form * window=NULL;
    void paintEvent(QPaintEvent * event);
    void mouseMoveEvent(QMouseEvent *et);//移动
    void mousePressEvent(QMouseEvent *et);//放下
    void mouseReleasedEvent(QMouseEvent * et);//释放

protected:
    QPoint M_mousepoint;
    QPoint movepoint;
    bool mousepress;

private slots:
    void on_enter_clicked();
    void on_exit_clicked();
    void changeImg();

private:
    Ui::Widget *ui;
    QLabel *label;
    QTimer *timer;
};
#endif // WIDGET_H
