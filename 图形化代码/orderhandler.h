#ifndef ORDERHANDLER_H
#define ORDERHANDLER_H

#include <QWidget>
#include <vector>
#define MAXSIZE 54010
#define DISHNUM 51
#define COMBONUM 51

class orderhandler : public QWidget
{
    Q_OBJECT
public:
    explicit orderhandler(QWidget *parent = nullptr);
signals:
};

struct incompletelist// 未完成订单组成链表
{
    int listplace; // 指向未完成的订单下标
    struct incompletelist *nextptr;
};

typedef struct // 订单节点
{
    int dishtime;
    QString finishtime;
    QString order;
    int label[51];
    int dishkind; // 有多少种单品
    int key;      // 餐品或套餐对应的数组下标
    int listnum;  // 订单对应其在订单数组的下标
} listnode;

typedef struct // 队列定义
{
    listnode Queue[MAXSIZE];
} queue;

struct dishnode
{
    QString dishname;
    int capacity;    // 餐品的现有储存量
    int maxcapacity; // 餐品的储存量上限
    int time;        // 餐品的制作时长
    int dishtime;    // 餐品已制作的时间
    int num;         // 食物对应的数组下标
};

struct combonode
{
    QString comboname;     // 套餐名
    QString combodish[51]; // 套餐内各餐品名
    int comboDish[51];       // 套餐内各餐品对应的dish数组下标
    int numdishes;           // 套餐含有的餐品数量
};

extern queue list;
extern struct dishnode dish[DISHNUM];
extern struct combonode combo[COMBONUM];
extern int totaldish, totalcombo; // 餐品总数和套餐总数
extern int n; //订单的总数量

#endif // ORDERHANDLER_H
