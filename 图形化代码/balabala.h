#ifndef BALABALA_H
#define BALABALA_H

#include <QWidget>
#include <QTimer>

namespace Ui {
class balabala;
}

class balabala : public QWidget
{
    Q_OBJECT

public:
    explicit balabala(QWidget *parent = nullptr);
    ~balabala();

private:
    Ui::balabala *ui;
    void insertTableItems();
    void fillTables();
};

#endif // BALABALA_H
