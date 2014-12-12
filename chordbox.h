#ifndef CHORDBOX_H
#define CHORDBOX_H

#include "config.h"

#include <QWidget>
#include <QWheelEvent>
#include "build/ui_chordbox.h"

class chordbox : public QWidget, public Ui::chordbox
{
    Q_OBJECT

public:
    chordbox(QWidget *parent = 0,  Qt::WFlags f = 0);
    ~chordbox();

protected:
    void keyPressEvent(QKeyEvent* keyEvent);
    void keyReleaseEvent(QKeyEvent* keyRelease);
    void wheelEvent(QWheelEvent* wheelEvent);

public slots:
    void chordCloseWin();
    void chordPlayProg();
    void chordOpenLegend();
    void chordClearProg();
    void chordUndoProg();
    void chordSaveProg();
    void chordWhatsThis();

    //inversion
    void triadRootToggled(bool);
    void triadFirstToggled(bool);
    void triadSecondToggled(bool);

    void sevRootToggled(bool);
    void sevFirstToggled(bool);
    void sevSecondToggled(bool);
    void sevThirdToggled(bool);

    void nineRootToggled(bool);
    void nineFirstToggled(bool);
    void nineSecondToggled(bool);
    void nineThirdToggled(bool);
    void nineFourthToggled(bool);

    void arpeggioToggled(bool);

    //recording

};

chordbox* getChordBoxPtr();

void setCurTriad(int);
void setCurSev(int);
void setCurNine(int);

void startChordRec(int);
void stopChordRec(int);

#endif // CHORDBOX_H
