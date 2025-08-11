#ifndef NEXT_H
#define NEXT_H

#include <QWidget>
#include <QTimer>

namespace Ui {
class next;
}

class next : public QWidget
{
    Q_OBJECT

public:
    explicit next(QWidget *parent = nullptr);
    ~next();

private:
    Ui::next *ui;
    void insertTableItems();
    void fillTable();
};

#endif // NEXT_H
