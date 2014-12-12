#ifndef QCHORDBUTTON_H
#define QCHORDBUTTON_H

#include "config.h"
#include <QPushButton>
#include <QKeyEvent>

class QChordButton : public QPushButton
{
    Q_OBJECT
    Q_PROPERTY(int chordId READ getChordId WRITE setChordId)

public:
            QChordButton(QWidget *parent);
    ~QChordButton();

    int getChordId();
    void setChordId(int);
    void setStyleSheet(const QString & styleSheet);

protected:
    void mousePressEvent(QMouseEvent* mouseEvent);
    void mouseReleaseEvent(QMouseEvent* mouseEvent);
    void paintEvent(QPaintEvent *e);

private:
    int chordId;
};

void playTriadChord(int);
void playSeventhChord(int);
void playNinthChord(int);

void stopTriadChord(int);
void stopSeventhChord(int);
void stopNinthChord(int);

#endif // QCHORDBUTTON_H
