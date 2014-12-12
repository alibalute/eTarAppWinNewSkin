#ifndef HELPWINDOW_H
#define HELPWINDOW_H

#include <config.h>

#include <QWidget>
#include "build/ui_helpwindow.h"

class helpwindow : public QWidget, public Ui::helpwindow
{
    Q_OBJECT

public:
    helpwindow(QWidget *parent = 0,  Qt::WFlags f = 0);
    ~helpwindow();

protected:
    void closeEvent(QCloseEvent *e);
};

helpwindow *getHelpPointer();

#endif // HELPWINDOW_H
