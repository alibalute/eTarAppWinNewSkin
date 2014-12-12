#ifndef CONSOLE_H
#define CONSOLE_H

#include "config.h"

#include <QWidget>
#include "ui_console.h"

class console : public QWidget, public Ui::console
{
	Q_OBJECT

public:
	console(QWidget *parent = 0,  Qt::WFlags f = 0);
	~console();

	void startBtStream();

	void noteOnEvent(unsigned int eNoteNum, unsigned int eVelocity, unsigned int eChannel);
	void noteOffEvent(unsigned int eNoteNum, unsigned int eChannel);
	void pitchBendEvent(unsigned int eNoteNum, unsigned int eChannel, unsigned int ePitchBend);
	void writeStatus(QString statusStr);
	void writeError(QString errorStr);
	void writeWarning(QString warnStr);

	QTextStream conStream;

public slots:
	void cursorToEnd();
	void clearScreen();
	
};

class TextEditIoDevice : public QIODevice 
{
    Q_OBJECT

public:
    TextEditIoDevice(QTextEdit *const textEdit, QObject *const parent) 
        : QIODevice(parent)
        , textEdit(textEdit)
    {
        open(QIODevice::WriteOnly|QIODevice::Text);
    }

    //...

protected:
    qint64 readData(char *data, qint64 maxSize) { return 0; }
    qint64 writeData(const char *data, qint64 maxSize)
    {
        if(textEdit)
        {
			cout << "writeData" << endl;
            textEdit->append(data);
        }
        return maxSize;
    }

private:
    QPointer<QTextEdit> textEdit;
};

console* getConsolePointer();

#endif // CONSOLE_H
