#ifndef HELPER_H
#define HELPER_H
#include <QString>

class Helper
{
public:
    Helper();
    static QString readAllText(const QString & filename, const QString & defvalue="") ;
    static bool writeAllText(const QString & filename, const QString & str) ;
    static QByteArray readAllBytes(const QString & filename) ;
    static bool writeAllBytes(const QString & filename, const QByteArray & data) ;
};

#endif // HELPER_H
