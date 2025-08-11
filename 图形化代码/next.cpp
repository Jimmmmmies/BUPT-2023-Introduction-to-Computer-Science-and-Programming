#include "next.h"
#include "ui_next.h"
#include "orderhandler.h"
#include <QTableView>
#include <QTimer>

//此窗口用于存放单品的库存和时间

next::next(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::next)
{
    ui->setupUi(this);
    resize(600, 800); // 宽度为800像素，高度为600像素
    ui->tableWidget->setColumnCount(3);
    QStringList header;
    header<<"菜品名"<<"库存"<<"制作时间";
    ui->tableWidget->setHorizontalHeaderLabels(header);
    ui->tableWidget->setColumnWidth(0,200);
    ui->tableWidget->setColumnWidth(1,75);
    ui->tableWidget->setColumnWidth(2,100);
    insertTableItems();//插入空行
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &next::fillTable);
    timer->start(1); // 每1ms触发一次定时器
}

next::~next()
{
    delete ui;
}

void next::insertTableItems()
{
    QTableWidgetItem *item[4];
    int i, nCount;
    for (i = 0; i < totaldish; i++)
    {
        nCount = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(nCount);
        // 在每一行中插入4个空白单元格
    }
}

void next::fillTable()
{
    for (int i = 0; i < totaldish; i++)
    {
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(dish[i + 1].dishname));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QString::number(dish[i + 1].capacity)));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(dish[i + 1].dishtime)));
    }
}
