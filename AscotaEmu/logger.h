#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>

class Logger : public QObject
{
    Q_OBJECT
public:
    void writeStr(const QString & str) ;
    void writeStringList(const QList<QString> & list) ;

signals:
    void receiveStr(const QString & str) ;
};

Logger * getLogger() ;

#endif // LOGGER_H
