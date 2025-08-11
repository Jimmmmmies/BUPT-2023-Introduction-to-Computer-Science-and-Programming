#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define DISHNUM 51  // 菜品数量
#define COMBONUM 51 // 套餐数量

int current_time;    // 当前时间
int w;               // 记录餐厅当前未完成的订单数量
int n, w1, w2;       // 订单数，停止接单阈值1和重新接单阈值2
int timecounter[51]; // 计时器
int totaldish, totalcombo;

struct node
{
    char dishtime[10];
    char order[50];
    struct node *nextptr;
    struct node *lastptr;
    int iscompleted; // 标记为1，则订单完成
    int label[51];   // 标记为1，则对应单品已完成
    char finishtime[10];
};
typedef struct node listnode;
listnode *head = NULL;
listnode *currentptr = NULL;
listnode *p = NULL;

struct dishnode
{
    char dishname[50];
    int capacity;    // 餐品的现有储存量
    int maxcapacity; // 餐品的储存量上限
    int time;        // 餐品的制作时长
    int num;         // 餐品的数组下标
} dish[DISHNUM];

struct combonode
{
    char comboname[50];     // 套餐名
    char combodish[51][50]; // 套餐内各餐品名
    int comboDish[51];      // 套餐内各餐品对应的dish数组下标
    int numdishes;          // 套餐含有的餐品数量
} combo[COMBONUM];

int caltime(char dishtime[10]);
char *timetostring(int t);
void createlist(listnode **head, listnode *currentptr);
void readfiledish();
void readfilecombo();
void updatecap(int t);
listnode *searchincompletenode();
void processhandler();
void checkprocesshandler();
int searchdishindex(char dishname[50]);
int searchcomboindex(char comboname[50]);
void init();
void scan_list(listnode *head);

void readfiledish() // 读取菜单菜品并存入结构体数组中
{
    FILE *fp;
    char temp[50];
    int a;
    int cnt = 0;
    if ((fp = fopen("D:\\Coding\\Jimmy vscode\\.vscode\\manu.txt", "r")) == NULL)
        printf("Fail to read the file.");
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
    char line[2500];
    int dishindex;
    int numcombos = 1;
    int startline = 6;
    if ((fp = fopen("D:\\Coding\\Jimmy vscode\\.vscode\\manu.txt", "r")) == NULL)
        printf("Fail to read the file.");
    else
    {
        for (int i = 1; i < startline; i++)
        {
            if (fgets(line, sizeof(line), fp) == NULL)
            {
                printf("Not enough lines.");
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

int searchdishindex(char dishname[50])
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

int searchcomboindex(char comboname[50])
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

void createlist(listnode **head, listnode *currentptr) // 构建双向链表
{
    listnode *mov = *head;
    if (*head == NULL)
    {
        *head = currentptr;
        currentptr->nextptr = NULL;
        currentptr->lastptr = NULL;
    }
    else
    {
        while (mov->nextptr != NULL)
            mov = mov->nextptr;
        mov->nextptr = currentptr;
        currentptr->lastptr = mov;
        currentptr->nextptr = NULL;
    }
}

void scan_list(listnode *head)
{
    listnode *temp = head;
    while (temp != NULL)
    {
        if (temp->nextptr == NULL)
            printf("%s", temp->finishtime);
        else
            printf("%s\n", temp->finishtime);
        temp = temp->nextptr;
    }
}

void init()
{
    memset(timecounter, 0, sizeof(timecounter));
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

listnode *searchincompletenode()
{
    listnode *temp = head;
    while (temp != NULL)
    {
        if (!temp->iscompleted)
            return temp;
        temp = temp->nextptr;
    }
    return NULL;
}

void processhandler()
{
    p = head;
    listnode *q = NULL;
    int index, close_time, open_time;
    char *str = NULL;
    while (current_time <= 86399)
    {
        if (p == NULL)
            break;
        if (!w)
        {
            updatecap(caltime(p->dishtime) - current_time);
            current_time = caltime(p->dishtime);
        }
        if (w && w <= w1)
        {
            q = head;
            while (1)
            {
                if (q == p && current_time == caltime(p->dishtime))
                    break;
                if (q == p)
                {
                    q = head;
                    current_time++;
                    updatecap(1);
                }
                if (searchdishindex(q->order) && !q->iscompleted)
                {
                    index = searchdishindex(q->order);
                    if (dish[index].capacity)
                    {
                        dish[index].capacity--;
                        q->iscompleted = 1;
                        str = timetostring(current_time);
                        strcpy(q->finishtime, str);
                        w--;
                    }
                }
                if (searchcomboindex(q->order) && !q->iscompleted)
                {
                    index = searchcomboindex(q->order);
                    int t = 0;
                    for (int i = 1; i <= combo[index].numdishes; i++)
                    {
                        if (dish[combo[index].comboDish[i]].capacity && !q->label[i])
                        {
                            dish[combo[index].comboDish[i]].capacity--;
                            q->label[i] = 1;
                        }
                        if (!dish[combo[index].comboDish[i]].capacity && !q->label[i])
                            t = 1;
                    }
                    if (!t)
                    {
                        q->iscompleted = 1;
                        w--;
                        str = timetostring(current_time);
                        strcpy(q->finishtime, str);
                    }
                }
                q = q->nextptr;
            }
        }
        if (searchdishindex(p->order) && !p->iscompleted)
        {
            index = searchdishindex(p->order);
            if (dish[index].capacity)
            {
                dish[index].capacity--;
                p->iscompleted = 1;
                str = timetostring(current_time);
                strcpy(p->finishtime, str);
            }
            else
                w++;
        }
        if (searchcomboindex(p->order) && !p->iscompleted)
        {
            index = searchcomboindex(p->order);
            int f = 0;
            for (int i = 1; i <= combo[index].numdishes; i++)
            {
                if (dish[combo[index].comboDish[i]].capacity && !p->label[i])
                {
                    dish[combo[index].comboDish[i]].capacity--;
                    p->label[i] = 1;
                }
                if (!dish[combo[index].comboDish[i]].capacity && !p->label[i])
                    f = 1;
            }
            if (!f)
            {
                p->iscompleted = 1;
                str = timetostring(current_time);
                strcpy(p->finishtime, str);
            }
            else
                w++;
        }
        p = p->nextptr;
        if (w > w1)
        {
            q = searchincompletenode();
            close_time = current_time;
            while (1)
            {
                if (q == p && w < w2)
                    break;
                if (q == p)
                {
                    q = searchincompletenode();
                    current_time++;
                    updatecap(1);
                }
                if (searchdishindex(q->order) && !q->iscompleted)
                {
                    index = searchdishindex(q->order);
                    if (dish[index].capacity)
                    {
                        dish[index].capacity--;
                        q->iscompleted = 1;
                        str = timetostring(current_time);
                        strcpy(q->finishtime, str);
                        w--;
                    }
                }
                if (searchcomboindex(q->order) && !q->iscompleted)
                {
                    index = searchcomboindex(q->order);
                    int flag = 0;
                    for (int i = 1; i <= combo[index].numdishes; i++)
                    {
                        if (dish[combo[index].comboDish[i]].capacity && !q->label[i])
                        {
                            dish[combo[index].comboDish[i]].capacity--;
                            q->label[i] = 1;
                        }
                        if (!dish[combo[index].comboDish[i]].capacity && !q->label[i])
                            flag = 1;
                    }
                    if (!flag)
                    {
                        q->iscompleted = 1;
                        w--;
                        str = timetostring(current_time);
                        strcpy(q->finishtime, str);
                    }
                }
                q = q->nextptr;
            }
            open_time = current_time + 1;
            while (p != NULL)
            {
                if (caltime(p->dishtime) > close_time && caltime(p->dishtime) < open_time)
                {
                    strcpy(p->finishtime, "Fail");
                    p->iscompleted = 1;
                }
                if (caltime(p->dishtime) >= open_time)
                    break;
                p = p->nextptr;
            }
        }
    }
}

void checkprocesshandler()
{
    p = head;
    int index;
    char *str = NULL;
    while (current_time <= 86399)
    {
        if (searchincompletenode() == NULL)
            break;
        if (p == NULL)
        {
            p = searchincompletenode();
            current_time++;
            updatecap(1);
        }
        if (searchdishindex(p->order) && !p->iscompleted)
        {
            index = searchdishindex(p->order);
            if (dish[index].capacity)
            {
                dish[index].capacity--;
                p->iscompleted = 1;
                str = timetostring(current_time);
                strcpy(p->finishtime, str);
            }
        }
        if (searchcomboindex(p->order) && !p->iscompleted)
        {
            index = searchcomboindex(p->order);
            int f = 0;
            for (int i = 1; i <= combo[index].numdishes; i++)
            {
                if (!dish[combo[index].comboDish[i]].capacity && !p->label[i])
                    f = 1;
                if (dish[combo[index].comboDish[i]].capacity && !p->label[i])
                {
                    dish[combo[index].comboDish[i]].capacity--;
                    p->label[i] = 1;
                }
            }
            if (!f)
            {
                p->iscompleted = 1;
                str = timetostring(current_time);
                strcpy(p->finishtime, str);
            }
        }
        p = p->nextptr;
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
    for (int i = 0; i < n; i++)
    {
        currentptr = (listnode *)malloc(sizeof(listnode));
        currentptr->iscompleted = 0;
        memset(currentptr->label, 0, sizeof(currentptr->label));
        scanf("%s", currentptr->dishtime);
        scanf("%s", currentptr->order);
        createlist(&head, currentptr);
    }
    processhandler();
    checkprocesshandler();
    scan_list(head);
    return 0;
}