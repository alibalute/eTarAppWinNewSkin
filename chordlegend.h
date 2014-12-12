#ifndef CHORDLEGEND_H
#define CHORDLEGEND_H

#include "config.h"

#include <QWidget>
#include "build/ui_chordlegend.h"

class chordlegend : public QWidget, public Ui::chordlegend
{
    Q_OBJECT

protected:
    void paintEvent(QPaintEvent*);

public:
    chordlegend(QWidget *parent = 0,  Qt::WFlags f = 0);
    ~chordlegend();

public slots:
    void chordCloseLegend();
};

chordlegend *getChordLegend();

#endif // CHORDLEGEND_H
