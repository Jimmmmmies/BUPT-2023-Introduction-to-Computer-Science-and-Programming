#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DISHNUM 51
#define COMBONUM 51
#define MAXSIZE 54010

int current_time;          // 当前时间
int w;                     // 记录餐厅当前未完成的订单数量
int n, w1, w2;             // 订单数，停止接单阈值1和重新接单阈值2
int timecounter[51];       // 计时器
int totaldish, totalcombo; // 餐品总数和套餐总数

typedef struct // 订单节点
{
    char dishtime[10];
    char finishtime[10];
    char order[100];
    int label[51];
    int dishkind; // 有多少种单品
    int key;      // 餐品或套餐对应的数组下标
    int listnum;  // 订单对应其在订单数组的下标
} listnode;
listnode y;

typedef struct // 队列定义
{
    listnode Queue[MAXSIZE];
} queue;
queue list;

typedef struct incompletelist // 未完成订单组成链表
{
    int listplace; // 指向未完成的订单下标
    struct incompletelist *nextptr;
} incompletelist;
incompletelist *head = NULL;
incompletelist *currentptr = NULL;
incompletelist *q = NULL;
incompletelist *p = NULL;

struct dishnode
{
    char dishname[100];
    int capacity;    // 餐品的现有储存量
    int maxcapacity; // 餐品的储存量上限
    int time;        // 餐品的制作时长
    int num;         // 食物对应的数组下标
} dish[DISHNUM];

struct combonode
{
    char comboname[100];     // 套餐名
    char combodish[51][100]; // 套餐内各餐品名
    int comboDish[51];       // 套餐内各餐品对应的dish数组下标
    int numdishes;           // 套餐含有的餐品数量
} combo[COMBONUM];

void readfiledish();
void readfilecombo();
void init();
void initialize();
void processhandler();
void updatecap(int t);
int caltime(char dishtime[10]);
int searchdishindex(char dishname[100]);
int searchcomboindex(char comboname[100]);
incompletelist *returnendnode();
char *timetostring(int t);

void readfiledish() // 读取菜单菜品并存入结构体数组中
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
            strcpy(dish[++cnt].dishname, temp);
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

void readfilecombo()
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
                strcpy(combo[numcombos].comboname, token);
                dishindex = 0;
                while ((token = strtok(NULL, " ")) != NULL)
                    strcpy(combo[numcombos].combodish[++dishindex], token);
            }
            combo[numcombos].numdishes = dishindex;
            numcombos++;
        }
    }
    fclose(fp);
}

int searchdishindex(char dishname[100])
{
    int ans = 0;
    for (int i = 1; i <= totaldish; i++)
    {
        if (!strcmp(dishname, dish[i].dishname))
        {
            ans = i;
            break;
        }
    }
    return ans;
}

int searchcomboindex(char comboname[100])
{
    int ans = 0;
    for (int i = 1; i <= totalcombo; i++)
    {
        if (!strcmp(comboname, combo[i].comboname))
        {
            ans = i;
            break;
        }
    }
    return ans;
}

int caltime(char dishtime[10]) // 计算某个订单完成的时间
{
    int hours, minutes, seconds;
    hours = minutes = seconds = 0;
    for (int i = 0; i <= 1; i++)
        hours = hours * 10 + dishtime[i] - '0';
    for (int i = 3; i <= 4; i++)
        minutes = minutes * 10 + dishtime[i] - '0';
    for (int i = 6; i <= 7; i++)
        seconds = seconds * 10 + dishtime[i] - '0';
    return hours * 3600 + minutes * 60 + seconds;
}

char *timetostring(int t)
{
    char *time = (char *)malloc(sizeof(char) * 9);
    int hours, minutes, seconds;
    hours = t / 3600;
    t %= 3600;
    minutes = t / 60;
    t %= 60;
    seconds = t;
    time[0] = (hours / 10) + '0';
    time[1] = (hours % 10) + '0';
    time[3] = (minutes / 10) + '0';
    time[4] = (minutes % 10) + '0';
    time[6] = (seconds / 10) + '0';
    time[7] = (seconds % 10) + '0';
    time[2] = time[5] = ':';
    time[8] = '\0';
    return time;
}

incompletelist *returnendnode()
{
    incompletelist *mov = head;
    while (mov->nextptr != NULL)
        mov = mov->nextptr;
    return mov;
}

void init()
{
    memset(timecounter, 0, sizeof(timecounter));
    head = (incompletelist *)malloc(sizeof(incompletelist));
    head->listplace = 0;
    head->nextptr = NULL;
    for (int i = 1; i <= totalcombo; i++)
    {
        for (int j = 1; j <= combo[i].numdishes; j++)
        {
            for (int k = 1; k <= totaldish; k++)
            {
                if (!strcmp(combo[i].combodish[j], dish[k].dishname))
                {
                    combo[i].comboDish[j] = dish[k].num;
                    break;
                }
            }
        }
    }
}

void initialize()
{
    for (int i = 1; i <= n; i++)
    {
        int index = searchdishindex(list.Queue[i].order);
        if (index)
        {
            list.Queue[i].dishkind = 1;
            list.Queue[i].key = index;
            continue;
        }
        else
        {
            list.Queue[i].key = searchcomboindex(list.Queue[i].order);
            list.Queue[i].dishkind = combo[list.Queue[i].key].numdishes;
            continue;
        }
    }
}

void updatecap(int t)
{
    for (int i = 1; i <= totaldish; i++)
    {
        if (dish[i].capacity < dish[i].maxcapacity)
            timecounter[i] += t;
        if (timecounter[i] >= dish[i].time)
        {
            dish[i].capacity += timecounter[i] / dish[i].time;
            if (dish[i].capacity >= dish[i].maxcapacity)
            {
                dish[i].capacity = dish[i].maxcapacity;
                timecounter[i] = 0;
            }
            else
                timecounter[i] = timecounter[i] % dish[i].time;
        }
    }
}

void processhandler()
{
    int listindex = 1;
    int switch_on, switch_flag, index; // switch_on等于1时系统打开，等于零时系统关闭，switch_flag为系统开闭的标志，为1时系统可以打开
    for (; current_time <= 86399; current_time++)
    {
        if (!switch_on)
        {
            if (switch_flag)
                switch_on = 1;
        }
        if (current_time > 25200)
            updatecap(1);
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
                strcpy(list.Queue[q->listplace].finishtime, timetostring(current_time));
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
        if (current_time == caltime(list.Queue[listindex].dishtime) && switch_on && listindex <= n)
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
                strcpy(list.Queue[listindex].finishtime, timetostring(current_time));
                listindex++;
            }
            else
            {
                w++;
                currentptr = returnendnode();
                currentptr->nextptr = (incompletelist *)malloc(sizeof(incompletelist));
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
        if (current_time == caltime(list.Queue[listindex].dishtime) && !switch_on && listindex <= n)
        {
            strcpy(list.Queue[listindex].finishtime, "Fail");
            listindex++;
        }
    }
}

int main(void)
{
    readfiledish();
    readfilecombo();
    scanf("%d", &n);
    w = 0;
    current_time = 25200;
    init();
    for (int i = 1; i <= n; i++)
    {
        scanf("%s", y.dishtime);
        scanf("%s", y.order);
        memset(y.label, 0, sizeof(y.label));
        y.listnum = i;
        list.Queue[i] = y;
    }
    initialize();
    processhandler();
    for (int i = 1; i < n; i++)
        printf("%s\n", list.Queue[i].finishtime);
    printf("%s", list.Queue[n].finishtime);
    return 0;
}