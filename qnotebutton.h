#ifndef QNOTEBUTTON_H
#define QNOTEBUTTON_H

#include <QToolButton>
#include <QKeyEvent>
#include "config.h"

class QNoteButton : public QToolButton
{
    Q_OBJECT
    Q_PROPERTY(int noteId READ getNoteId WRITE setNoteId)

public:
            QNoteButton(QWidget *parent);
    ~QNoteButton();

    int getNoteId();
    void setNoteId(int);

protected:
    void mousePressEvent(QMouseEvent* mouseEvent);
    void mouseReleaseEvent(QMouseEvent* mouseEvent);

private:
    int noteId;
};

#endif // QNOTEBUTTON_H
