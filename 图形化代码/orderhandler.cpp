#include "orderhandler.h"

orderhandler::orderhandler(QWidget *parent)
    : QWidget{parent}
{
}

queue list;
struct dishnode dish[DISHNUM];
struct combonode combo[COMBONUM];
int totaldish, totalcombo; // 餐品总数和套餐总数
int n = 0; //订单的总数量
