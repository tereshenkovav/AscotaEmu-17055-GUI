#include "ascotaterminal.h"
#include <QPainter>
#include <QFontDatabase>

AscotaTerminal::AscotaTerminal(QObject *parent):QObject(parent)
{
    setTerminalWidth(DEFAULT_WIDTH) ;
    setSymbolWidth(32) ;
    setSymbolHeight(64) ;

    tekpen = QPen(Qt::black, 1, Qt::SolidLine) ;
    QString msg ;
    setFont("Courier New", &msg) ;
}

void AscotaTerminal::setTerminalWidth(int w)
{
    this->w = w ;
    clear() ;
}

void AscotaTerminal::setSymbolWidth(int sw)
{
    this->sw = sw ;
}

void AscotaTerminal::setSymbolHeight(int sh)
{
    this->sh = sh ;
}

void AscotaTerminal::setColor(int c)
{
    tekpen.setColor(c==0?Qt::black:Qt::red) ;
}

void AscotaTerminal::setPos(int x, int y)
{
    this->x = x ;
    this->y = y ;
}

QPoint AscotaTerminal::getPos() const
{
    return QPoint(x,y) ;
}

bool AscotaTerminal::setFont(const QString &fontname, QString *result)
{
    tekfont = QFont(fontname,72) ;
    tekfont.setBold(true) ;
    if (!QFontDatabase().families().contains(fontname)) {
        *result = QFontInfo(tekfont).family();
        return false ;
    }
    else
        return true ;
}

void AscotaTerminal::printText(const QString &str)
{
    for (auto c: str) {
        QString tek = QString(c) ;

        int wblock = QFontMetrics(tekfont).width(tek) ;
        int hblock = QFontMetrics(tekfont).height() ;

        QImage block(wblock,hblock,QImage::Format_ARGB32) ;
        block.fill(QColor::fromRgb(0,0,0,0)) ;
        QPainter pblock ;
        pblock.begin(&block) ;
        pblock.setRenderHint(QPainter::Antialiasing, true);
        pblock.setPen(tekpen);
        pblock.setFont(tekfont) ;
        pblock.drawText(QRect(0,0,wblock,hblock),tek) ;
        pblock.end() ;

        block = block.scaled(sw,sh) ;

        if (x+sw>=data.width()) emit on_print_outborder() ;
        if (y+sh>=data.height()) {
            h = data.height()+sh ;
            QPixmap newdata(data.width(),h) ;
            p.begin(&newdata) ;
            p.fillRect(0,0,newdata.width(),h,QBrush(Qt::white)) ;
            p.setRenderHint(QPainter::Antialiasing, false);
            p.drawPixmap(0,0,data) ;
            p.end();
            data.swap(newdata) ;
        }

        p.begin(&data) ;
        p.setRenderHint(QPainter::Antialiasing, true);
        p.drawImage(x,y,block) ;
        p.end();

        x+=sw ;
    }

    data_updated() ;
}

void AscotaTerminal::printTextEx(int x, int y, int c, const QString &str)
{
    int backx = this->x ;
    int backy = this->y ;
    QColor backc = tekpen.color() ;
    setPos(x,y) ;
    setColor(c) ;
    printText(str) ;
    this->x = backx ;
    this->y = backy ;
    tekpen.setColor(backc) ;
}

void AscotaTerminal::clear()
{
    x=0 ;
    y=0 ;
    h = INITIAL_HEIGHT ;

    data = QPixmap(w,h) ;
    p.begin(&data) ;
    p.fillRect(0,0,data.width(),h,QBrush(Qt::white)) ;
    p.end() ;
    emit data_updated() ;
}

const QPixmap &AscotaTerminal::getData() const
{
    return data ;
}
