#ifndef CONSOLEPROGRESSBAR_H
#define CONSOLEPROGRESSBAR_H

#include <QObject>
#include <QTextStream>
#include <windows.h>

enum ConsoleColor
{
        Black         = 0,
        Blue          = 1,
        Green         = 2,
        Cyan          = 3,
        Red           = 4,
        Magenta       = 5,
        Brown         = 6,
        LightGray     = 7,
        DarkGray      = 8,
        LightBlue     = 9,
        LightGreen    = 10,
        LightCyan     = 11,
        LightRed      = 12,
        LightMagenta  = 13,
        Yellow        = 14,
        White         = 15
};

class ConsoleProgressBar : public QObject
{
    Q_OBJECT
private:
    QTextStream * qout ;
    HANDLE hConsole ;
    int lastv ;
public:
    explicit ConsoleProgressBar(QTextStream * qout, QObject *parent = nullptr);

public slots:
    void showProgress(int tek, int all) ;
    void writeMessage(const QString & msg) ;
    void writeMessageColored(const QString & msg, ConsoleColor color) ;

signals:

};

#endif // CONSOLEPROGRESSBAR_H
