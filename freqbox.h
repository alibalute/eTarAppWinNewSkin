#ifndef FREQBOX_H
#define FREQBOX_H

#include "config.h"

#include <QWidget>
#include "build/ui_freqbox.h"

class freqbox : public QWidget, public Ui::freqbox
{
    Q_OBJECT

protected:
    void paintEvent(QPaintEvent*);

public:
    freqbox(QWidget *parent = 0,  Qt::WFlags f = 0);
    ~freqbox();

public slots:
    void saveFreqSelection();
    void closeFreqWindow();
    void playFreqNote(int);
};

void setLastFreqNote(int);
void setFreqWindowFlag(bool);

#endif // FREQBOX_H
