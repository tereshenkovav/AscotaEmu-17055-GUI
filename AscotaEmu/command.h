#ifndef COMMAND_H
#define COMMAND_H

#include <QString>
#include <optional>

struct Command {
    int pos ;
    QString cmd ;
    QString src ;
    int src_line_num ;
    static std::optional<Command> createCommand(const QString & src, int src_line_num, QString * errmsg) ;
};

#endif // COMMAND_H
