#include "helper.h"

#include <QFile>

Helper::Helper()
{

}

QString Helper::readAllText(const QString & filename, const QString & defvalue) {
    QFile file(filename);
    if (!file.exists()) return defvalue ;
    if (!file.open(QIODevice::ReadOnly)) return defvalue ;

    QString res = file.readAll() ;
    file.close();
    return res ;
}

bool Helper::writeAllText(const QString &filename, const QString &str)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return false ;
    file.write(str.toUtf8()) ;
    file.close();
    return true ;
}

QByteArray Helper::readAllBytes(const QString & filename) {
    QFile file(filename);
    if (!file.exists()) return QByteArray() ;
    if (!file.open(QIODevice::ReadOnly)) return QByteArray() ;

    QByteArray res = file.readAll() ;
    file.close();
    return res ;
}

bool Helper::writeAllBytes(const QString &filename, const QByteArray &data)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return false ;
    file.write(data) ;
    file.close();
    return true ;
}


