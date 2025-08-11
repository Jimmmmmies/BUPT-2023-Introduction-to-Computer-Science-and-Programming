#include "balabala.h"
#include "ui_balabala.h"
#include "orderhandler.h"
#include <QTableWidgetItem>
#include <QTime>

//此窗口用于存放已完成订单的信息



balabala::balabala(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::balabala)
{
    ui->setupUi(this);
    resize(600, 800);
    ui->tableWidget->setColumnCount(3);
    QStringList header;
    header<<"下单时间"<<"菜品名"<<"完成时间";
    ui->tableWidget->setHorizontalHeaderLabels(header);
    ui->tableWidget->setColumnWidth(0,120);
    ui->tableWidget->setColumnWidth(1,200);
    ui->tableWidget->setColumnWidth(2,120);
    insertTableItems();//插入空行
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &balabala::fillTables);
    timer->start(1); // 每1ms触发一次定时器
}

balabala::~balabala()
{
    delete ui;
}
void balabala::insertTableItems()
{
    QTableWidgetItem *item[4];
    int i, nCount;
    for (i = 0; i < n; i++)
    {
        nCount = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(nCount);
        // 在每一行中插入4个空白单元格
    }
}

void balabala::fillTables()
{
    for (int i = 0; i < n; i++)
    {
        int startSeconds = list.Queue[i + 1].dishtime;
        QString startTime = QTime::fromMSecsSinceStartOfDay(startSeconds * 1000).toString("hh:mm:ss");
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(startTime));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(list.Queue[i + 1].order));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(list.Queue[i + 1].finishtime));
    }
}
