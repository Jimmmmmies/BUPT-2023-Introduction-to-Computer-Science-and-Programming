#include "form.h"
#include "ui_form.h"
#include "orderhandler.h"
#include <QPixmap>
#include <QStringList>
#include <QHBoxLayout>
#include <QFont>
#include <QDateTime>
#include <QTimer>
#include "balabala.h"
#include "next.h"

form::form(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::form),
    scrollarea(new QScrollArea(this)),
    scrollwidget(new QWidget),
    gridlayout(new QGridLayout(scrollwidget)),
    player(new QSoundEffect(this))
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    scrollwidget->setLayout(gridlayout);
    //设置滚轮
    scrollarea->setWidget(scrollwidget);
    scrollarea->setWidgetResizable(true);
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(scrollarea);
    setLayout(mainLayout);
    scrollarea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    //设置bgm
    player->setSource(QUrl::fromLocalFile("D:\\Coding\\Qt projects\\Mcdonald\\mcdonaldburger_remix.wav"));
    player->setLoopCount(QSoundEffect::Infinite);
    player->play();
    //单品名字的列表
    QStringList dishname = {"BigMac","Fries","Coke","McChicken","Sprite",
                            "SpicyMcChicken","Fanta","McWings","Coca-Cola",
                            "CaesarSalad","GrilledChickenPieces","Croutons","SpecialDressing",
                            "IceCream","ChocolateSauce","CrushedNuts","MiniBurger","Juice"};
    //套餐名字的列表
    QStringList comboname = {"BigMacCombo","McChickenCombo","SpicyMcChickenCombo","McWingsCombo","CaesarSaladCombo",
                             "IceCreamCombo","LittleTreasureCombo"};
    //插入餐品图片，左对齐
    for(int i = 0; i < dishname.size(); ++i){
        QWidget *itemwidget = new QWidget(this);
        QHBoxLayout *itemlayout = new QHBoxLayout(itemwidget);
        //插入图片
        QLabel *imagelabel = new QLabel(this);
        QPixmap pixmap(":/" + QString::number(i + 1) + ".jpg");
        imagelabel->setPixmap(pixmap);
        imagelabel->setScaledContents(true);
        imagelabel->setFixedSize(200, 200);
        //插入文本
        QLabel *itemlabel = new QLabel(dishname[i], this);
        QFont font = itemlabel->font();
        font.setPointSize(16);
        font.setBold(true);
        itemlabel->setFont(font);
        //创建下单按钮
        QPushButton *orderbutton = new QPushButton("Order now!",this);
        connect(orderbutton, &QPushButton::clicked, this, [this, dishname, i]() {
            orderbuttonclicked(dishname[i]);
        });
        itemlayout->addWidget(imagelabel);
        itemlayout->addWidget(itemlabel);
        itemlayout->addWidget(orderbutton);
        itemlayout->setAlignment(Qt::AlignLeft);
        gridlayout->addWidget(itemwidget);
    }
    for(int i = 0; i < comboname.size(); ++i){
        QWidget *itemwidget = new QWidget(this);
        QHBoxLayout *itemlayout = new QHBoxLayout(itemwidget);
        //插入图片
        QLabel *imagelabel = new QLabel(this);
        QPixmap pixmap(":/" + QString::number(i + 1 + dishname.size()) + ".jpg");
        imagelabel->setPixmap(pixmap);
        imagelabel->setScaledContents(true);
        imagelabel->setFixedSize(200, 200);
        //插入文本
        QLabel *itemlabel = new QLabel(comboname[i], this);
        QFont font = itemlabel->font();
        font.setPointSize(16);
        font.setBold(true);
        itemlabel->setFont(font);
        //创建下单按钮
        QPushButton *orderbutton = new QPushButton("Order now!",this);
        connect(orderbutton, &QPushButton::clicked, this, [this, comboname, i]() {
            orderbuttonclicked(comboname[i]);
        });
        itemlayout->addWidget(imagelabel);
        itemlayout->addWidget(itemlabel);
        itemlayout->addWidget(orderbutton);
        itemlayout->setAlignment(Qt::AlignLeft);
        gridlayout->addWidget(itemwidget);
    }
    gridlayout->setAlignment(Qt::AlignLeft);
    readfiledish();
    readfilecombo();
    init();
    head->listplace = 0;
    head->nextptr = NULL;
    //计时器定义
    tmr = new QTimer(this);
    /*QDateTime datetime = QDateTime::currentDateTime();
    QString now = datetime.toString("yyyy-MM-dd HH:mm:ss");*/
    hour = minute = second = 0;
    start_running();
    connect(tmr,SIGNAL(timeout()),this,SLOT(running()));
    ui->lcdNumber_1->display(7);
}

form::~form()
{
    delete ui;
}

void form::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawPixmap(0,0,width(),height(),QPixmap(":/menupage.jpg"));
    this->move(500,150);
    this->resize( QSize( 600, 800 ));
}

void form:: mouseMoveEvent(QMouseEvent *et)//移动
{
    if(mousepress)
    {
        QPoint movePos = et->globalPosition().toPoint();
        move(movePos-movepoint);
    }
}

void form:: mousePressEvent(QMouseEvent *et)//放下
{
    if(et->button()==Qt::LeftButton)
    {
        mousepress = true;
    }
    movepoint = et->globalPosition().toPoint()-pos();
}

void form:: mouseReleasedEvent(QMouseEvent * et)//释放
{
    Q_UNUSED(et);
    mousepress = false;
}

void form:: orderbuttonclicked(const QString &name)
{
    QMessageBox::information(this, "Order", "Your order has been placed!");
    n++;
    list.Queue[n].order = name;
    list.Queue[n].dishtime = current_time;
    list.Queue[n].listnum = n;
    memset(list.Queue[n].label,0,sizeof(list.Queue[n].label));
    list.Queue[n].key = searchdishindex(list.Queue[n].order);
    if(!list.Queue[n].key){
        list.Queue[n].key = searchcomboindex(list.Queue[n].order);
        list.Queue[n].dishkind = combo[list.Queue[n].key].numdishes;
    }
    else
        list.Queue[n].dishkind = 1;
}

void form:: start_running()
{
    current_time = 25200;
    tmr->start(1000);
}

void form:: speedup()
{
    tmr->start(30);
}

void form::on_pushButton_2_clicked()
{
    tmr->start(1000);
}

void form:: running()
{

    int shi=hour+current_time/3600;
    int fen=minute+(current_time)%3600/60;
    int miao=second+(current_time)%60;
    if(miao>=60)
    {
        miao-=60;
        fen++;
    }
    if(fen>=60)
    {
        fen-=60;
        shi++;
    }
    ui->lcdNumber_1->display(shi);
    ui->lcdNumber_2->display(fen);
    ui->lcdNumber_3->display(miao);
    if(current_time==86400)
        tmr->stop();
    if(current_time > 25200)
        updatecap(1);
    processhandler();
    current_time++;
}

void form:: on_speedup_clicked()
{
    speedup();
}

void form:: readfiledish() // 读取菜单菜品并存入结构体数组中
{
    FILE *fp;
    char temp[100];
    int a;
    int cnt = 0;
    if ((fp = fopen("D:\\Coding\\Jimmy vscode\\.vscode\\manu.txt", "r")) == NULL)
        printf("Fail to read the file.\n");
    else
    {
        if (fscanf(fp, "%d", &a) != EOF)
            totaldish = a;
        if (fscanf(fp, "%d", &a) != EOF)
            totalcombo = a;
        while (fscanf(fp, "%s", temp) != EOF)
        {
            dish[++cnt].dishname += temp;
            if (cnt >= totaldish)
                break;
        }
        while (fscanf(fp, "%d", &a) != EOF)
        {
            dish[++cnt - totaldish].time = a;
            dish[cnt - totaldish].num = cnt - totaldish;
            if (cnt >= 2 * totaldish)
                break;
        }
        while (fscanf(fp, "%d", &a) != EOF)
        {
            dish[++cnt - 2 * totaldish].maxcapacity = a;
            if (cnt >= 3 * totaldish)
                break;
        }
        if (fscanf(fp, "%d", &a) != EOF)
            w1 = a;
        if (fscanf(fp, "%d", &a) != EOF)
            w2 = a;
    }
    fclose(fp);
}

void form:: readfilecombo()
{
    FILE *fp;
    char line[5000];
    int dishindex;
    int numcombos = 1;
    int startline = 6;
    if ((fp = fopen("D:\\Coding\\Jimmy vscode\\.vscode\\manu.txt", "r")) == NULL)
        printf("Fail to read the file.\n");
    else
    {
        for (int i = 1; i < startline; i++)
        {
            if (fgets(line, sizeof(line), fp) == NULL)
            {
                printf("Not enough lines.\n");
                fclose(fp);
                exit(EXIT_FAILURE);
            }
        }
        while (fgets(line, sizeof(line), fp) != NULL)
        {
            line[strcspn(line, "\n")] = '\0';
            char *token = strtok(line, " ");
            if (token != NULL)
            {
                combo[numcombos].comboname += token;
                dishindex = 0;
                while ((token = strtok(NULL, " ")) != NULL)
                    combo[numcombos].combodish[++dishindex] += token;
            }
            combo[numcombos].numdishes = dishindex;
            numcombos++;
        }
    }
    fclose(fp);
}

int form:: searchdishindex(QString &name)
{
    int ans = 0;
    for (int i = 1; i <= totaldish; i++)
    {
        if (name == dish[i].dishname)
        {
            ans = i;
            break;
        }
    }
    return ans;
}

int form:: searchcomboindex(QString &name)
{
    int ans = 0;
    for (int i = 1; i <= totalcombo; i++)
    {
        if (name == combo[i].comboname)
        {
            ans = i;
            break;
        }
    }
    return ans;
}

void form:: updatecap(int t)
{
    for (int i = 1; i <= totaldish; i++)
    {
        if (dish[i].capacity < dish[i].maxcapacity)
            dish[i].dishtime += t;
        if (dish[i].dishtime >= dish[i].time)
        {
            dish[i].capacity += dish[i].dishtime / dish[i].time;
            if (dish[i].capacity >= dish[i].maxcapacity)
            {
                dish[i].capacity = dish[i].maxcapacity;
                dish[i].dishtime = 0;
            }
            else
                dish[i].dishtime = dish[i].dishtime % dish[i].time;
        }
    }
}

void form:: init()
{
    for (int i = 1; i <= totalcombo; i++)
    {
        for (int j = 1; j <= combo[i].numdishes; j++)
        {
            for (int k = 1; k <= totaldish; k++)
            {
                if (combo[i].combodish[j] == dish[k].dishname)
                {
                    combo[i].comboDish[j] = dish[k].num;
                    break;
                }
            }
        }
    }
}

char * form:: timetostring(int t)
{
    char *time = (char *)malloc(sizeof(char) * 9);
    int hours = t / 3600;
    int minutes = (t % 3600) / 60;
    int seconds = t % 60;
    sprintf(time, "%02d:%02d:%02d", hours, minutes, seconds);
    return time;
}

struct incompletelist* returnendnode(struct incompletelist* temp)
{
    struct incompletelist *mov = temp;
    while (mov->nextptr != NULL)
        mov = mov->nextptr;
    return mov;
}

void form:: processhandler()
{
    int index;
    if (!switch_on)
    {
        if (switch_flag)
            switch_on = 1;
    }
    p = head;
    q = head->nextptr;
    while (q != NULL)
    {
        index = list.Queue[q->listplace].key;
        int note = 0;
        if (list.Queue[q->listplace].dishkind == 1)
        {
            if (dish[index].capacity)
            {
                dish[index].capacity--;
                note = 1;
            }
        }
        else
        {
            int flag = 0;
            for (int i = 1; i <= combo[index].numdishes; i++)
            {
                if (!dish[combo[index].comboDish[i]].capacity && !list.Queue[q->listplace].label[i])
                    flag = 1;
                if (dish[combo[index].comboDish[i]].capacity && !list.Queue[q->listplace].label[i])
                {
                    list.Queue[q->listplace].label[i] = 1;
                    dish[combo[index].comboDish[i]].capacity--;
                }
            }
            if (!flag)
                note = 1;
        }
        if (note)
        {
            list.Queue[q->listplace].finishtime += timetostring(current_time);
            w--;
            p->nextptr = q->nextptr;
            q = p->nextptr;
            if (w < w2)
                switch_flag = 1;
        }
        else
        {
            p = p->nextptr;
            q = q->nextptr;
        }
    }
    if (current_time == list.Queue[listindex].dishtime && switch_on && listindex <= n)
    {
        index = list.Queue[listindex].key;
        int note = 0;
        if (list.Queue[listindex].dishkind == 1)
        {
            if (dish[index].capacity)
            {
                dish[index].capacity--;
                note = 1;
            }
        }
        else
        {
            int flag = 0;
            for (int i = 1; i <= combo[index].numdishes; i++)
            {
                if (!dish[combo[index].comboDish[i]].capacity && !list.Queue[listindex].label[i])
                    flag = 1;
                if (dish[combo[index].comboDish[i]].capacity && !list.Queue[listindex].label[i])
                {
                    list.Queue[listindex].label[i] = 1;
                    dish[combo[index].comboDish[i]].capacity--;
                }
            }
            if (!flag)
                note = 1;
        }
        if (note)
        {
            list.Queue[listindex].finishtime += timetostring(current_time);
            listindex++;
        }
        else
        {
            w++;
            currentptr = returnendnode(head);
            currentptr->nextptr = (struct incompletelist*)malloc(sizeof(struct incompletelist));
            currentptr = currentptr->nextptr;
            currentptr->nextptr = NULL;
            currentptr->listplace = listindex;
            listindex++;
            if (w > w1)
            {
                switch_on = 0;
                switch_flag = 0;
            }
        }
    }
    if (current_time == list.Queue[listindex].dishtime && !switch_on && listindex <= n)
    {
        list.Queue[listindex].finishtime += "Fail";
        listindex++;
    }
}

void form::on_remain_clicked()
{
    next *p=new next();
    p->show();
}


void form::on_finish_clicked()
{
    balabala *w= new balabala;
    w->show();
}


void form::on_pushButton_clicked()
{
    close();
}
