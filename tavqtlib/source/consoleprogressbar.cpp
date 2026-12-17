#include "consoleprogressbar.h"

ConsoleProgressBar::ConsoleProgressBar(QTextStream * qout, QObject *parent) : QObject(parent)
{
    this->qout = qout ;
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    lastv=-1 ;
}

void ConsoleProgressBar::showProgress(int tek, int all)
{
    int v = (100*tek/all) ;
    if (v==lastv) return ;
    COORD pos;
    CONSOLE_SCREEN_BUFFER_INFO csbi ;
    GetConsoleScreenBufferInfo(hConsole,&csbi) ;
    pos.X = 0 ;
    pos.Y = csbi.dwCursorPosition.Y ;
    SetConsoleCursorPosition(hConsole,pos) ;
    (*qout)<<v<<"%" ;
    qout->flush() ;
    SetConsoleCursorPosition(hConsole,pos) ;
    lastv=v ;
}

void ConsoleProgressBar::writeMessage(const QString &msg)
{
    (*qout)<<msg<<endl ;
}

void ConsoleProgressBar::writeMessageColored(const QString &msg, ConsoleColor color)
{
    SetConsoleTextAttribute(hConsole, (WORD)((ConsoleColor::Black << 4) | color));
    (*qout)<<msg<<endl ;
    SetConsoleTextAttribute(hConsole, (WORD)((ConsoleColor::Black << 4) | ConsoleColor::LightGray));
}
