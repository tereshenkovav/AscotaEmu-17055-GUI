#include "command.h"

#include <QStringList>

std::optional<Command> Command::createCommand(const QString &src, int src_line_num, QString * errmsg)
{
    Command cmd ;
    cmd.src = src ;
    cmd.pos = -1 ;
    cmd.cmd = "?" ;
    cmd.src_line_num = src_line_num ;
    QStringList tmp = src.split("/") ;
    if (tmp.length()>=2) {
        bool isok ;
        cmd.pos=tmp[0].trimmed().toInt(&isok) ;
        cmd.cmd=tmp[1].trimmed() ;
        if ((!isok)||(cmd.pos<0)) {
            *errmsg = "В команде " + src + " первая часть не является целым положительным числом" ;
            return std::nullopt ;
        }
        else
            return cmd ;
    }
    else {
        *errmsg = "Не найден символ-разделитель / в команде " + src ;
        return std::nullopt ;
    }
}
