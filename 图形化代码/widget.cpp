#include "widget.h"
#include "./ui_widget.h"
#include "form.h"
#include <QLabel>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    label=new QLabel(this);
    label->setGeometry(QRect(150,163,161,158));
    QPixmap pixmap(":/1.1.1.jpg");
    label->setPixmap(pixmap.scaled(label->width(),label->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation));
    this->setWindowFlag(Qt::FramelessWindowHint);
    window = new form;
    timer= new QTimer;
    connect(timer,SIGNAL(timeout()),this,SLOT(changeImg()));
    timer->start(1000);
}
int i=1;
void Widget::changeImg()
{
    if(i<5)
    {
        i++;
        QString p = ":/1.1." + QString::number(i, 10) + ".jpg";
        QPixmap pixmap(p);
        label->setPixmap(pixmap.scaled(label->width(), label->height(), Qt::KeepAspectRatio, Qt::SmoothTransformation)); // 保持图片比例并平滑缩放
    }
    else
    {
        i = 0;
    }
}

Widget::~Widget()
{
    delete ui;
}

void Widget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawPixmap(0,0,width(),height(),QPixmap(":/homepage.png"));
    this->move(500,150);
    this->resize( QSize( 600, 800 ));
}

void Widget:: mouseMoveEvent(QMouseEvent *et)//移动
{
    if(mousepress)
    {
        QPoint movePos = et->globalPosition().toPoint();
        move(movePos-movepoint);
    }
}
void Widget:: mousePressEvent(QMouseEvent *et)//放下
{
    if(et->button()==Qt::LeftButton)
    {
        mousepress = true;
    }
    movepoint = et->globalPosition().toPoint()-pos();
}
void Widget:: mouseReleasedEvent(QMouseEvent * et)//释放
{
    Q_UNUSED(et);
    mousepress = false;
}

void Widget::on_enter_clicked()
{
    this->hide();
    window->show();
}

void Widget::on_exit_clicked()
{
    close();
}
