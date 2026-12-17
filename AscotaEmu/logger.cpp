#include "logger.h"

Logger * logger = NULL;

Logger * getLogger() {
    if (logger==NULL) logger = new Logger() ;
    return logger ;
}

void Logger::writeStr(const QString &str)
{
    emit receiveStr(str) ;
}

void Logger::writeStringList(const QList<QString> &list)
{
    for (const QString & msg: list)
        writeStr(msg);
}
