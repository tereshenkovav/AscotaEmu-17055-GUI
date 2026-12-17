#ifndef ASCOTATERMINAL_H
#define ASCOTATERMINAL_H
#include <QPixmap>
#include <QObject>
#include <QPen>
#include <QFont>
#include <QPainter>

const int INITIAL_HEIGHT = 160 ;
const int DEFAULT_WIDTH = 640 ;

class AscotaTerminal: public QObject
{
    Q_OBJECT
private:
    QPixmap data;
    int x ;
    int y ;
    int sw ;
    int sh ;
    int h ;
    int w ;
    QPen tekpen ;
    QFont tekfont ;
    QPainter p;
public:
    explicit AscotaTerminal(QObject *parent = 0);
    void setTerminalWidth(int w) ;
    void setSymbolWidth(int sw) ;
    void setSymbolHeight(int sh) ;
    void setColor(int c) ;
    void setPos(int x, int y) ;
    QPoint getPos() const ;
    bool setFont(const QString & fontname, QString * result) ;
    void printText(const QString & str) ;
    void printTextEx(int x, int y, int c, const QString & str) ;
    void clear() ;
    const QPixmap & getData() const ;
signals:
    void data_updated() ;
    void on_print_outborder() ;
};

#endif // ASCOTATERMINAL_H
