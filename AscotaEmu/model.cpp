#include "model.h"
#include <algorithm>

const int COUNT_FREE_COLS = 2 ; // Число свободных значений

TranslatedLine TranslatedLine::newEmptyLine() {
    TranslatedLine line ;
    line.src_line_num1 = -1 ;
    line.src_line_num2 = -1 ;
    return line ;
}

Model::Model()
{
    src = "" ;
    lines.clear() ;
    rule = RewriteRule::Allow ;
}

int Model::CountFreeCols()
{
    return COUNT_FREE_COLS ;
}

void Model::setFromText(const QString &text)
{
    src = text ;
    lines.clear();
    for (QString s: src.split("\n"))
        lines.append(s.trimmed()) ;
}

int Model::getLinesCount() const
{
    return lines.count() ;
}

QString Model::getLine(int i) const
{
    return lines[i] ;
}

QString Model::getSrc() const
{
    return src ;
}

void Model::setCurrentSrcNum(int v)
{
    current_src_num = v ;
}

void Model::clearTranslated()
{
    translated.clear() ;
    allposes.clear() ;
}

void Model::addTranslatedAt(int num, const QList<QString> &list)
{
    messages.clear() ;
    // Если записей не хватает, то добиваем
    while (translated.size()<=num)
        translated.append(TranslatedLine::newEmptyLine()) ;

    TranslatedLine row = translated[num] ;

    for (int i=0; i<list.count(); i++) {
        QString msg ;
        auto res = Command::createCommand(list[i],current_src_num,&msg) ;
        if (!res) {
            messages.append(QString("Ошибка: "+msg)) ;
        }
        else {
            Command cmd = *res ;
            if (!allposes.contains(cmd.pos)) {
                allposes.append(cmd.pos)  ;
                std::sort(allposes.begin(),allposes.end()) ;
            }
            int idx = -1 ;
            for (int j=0; j<row.commands.size(); j++)
                if (row.commands[j].pos == cmd.pos)
                    idx = j ;
            if (idx!=-1) {               
                messages.append(QString("Предупреждение: перезапись стопа %1 в строке %2 в позиции %3").arg
                                (row.commands[idx].cmd).arg(num).arg(cmd.pos)) ;
                if (rule!=RewriteRule::Deny) row.commands[idx] = cmd ;
            }
            else
                row.commands.append(cmd) ;
        }
    }
    // Пишем ряд обратно
    translated[num]=row ;
}

void Model::setLineValues(int num, const QString &str1, const QString &str2)
{
    // Если записей не хватает, то добиваем
    while (translated.size()<=num)
        translated.append(TranslatedLine::newEmptyLine()) ;

    translated[num].str1=str1 ;
    translated[num].src_line_num1=current_src_num ;
    translated[num].str2=str2 ;
    translated[num].src_line_num2=current_src_num ;
}

int Model::getTranslatedCount() const
{
    return translated.size() ;
}

int Model::getAllPosesCount() const
{
    return allposes.count() ;
}

int Model::getPoseAt(int i) const
{
    return allposes[i] ;
}

QString Model::getTranslatedByPos(int i, int pos) const
{
    if (translated.size()<=i) return "" ;
    for (int j=0; j<translated[i].commands.size(); j++)
        if (translated[i].commands[j].pos==pos) return translated[i].commands[j].src ;
    return "" ;
}

QString Model::getLineValue1(int i) const
{
    if (translated.size()<=i) return "" ;
    return translated[i].str1 ;
}

QString Model::getLineValue2(int i) const
{
    if (translated.size()<=i) return "" ;
    return translated[i].str2 ;
}

QList<QString> Model::getTranslatedSrc(int i) const
{
    QList<QString> list ;
    if (translated.size()<=i) return list ;
    for (int j=0; j<translated[i].commands.size(); j++)
        list.append(translated[i].commands[j].src) ;
    return list ;
}

const QList<QString> &Model::getMessages() const
{
    return messages ;
}

QList<int> Model::getSrcRowsByBinCells(const QList<QPoint> &bincells) const
{
    QList<int> res ;
    for (QPoint p: bincells)
        if (translated.size()>p.y()) {
            // Обработка свободных значений
            if (p.x()<COUNT_FREE_COLS) {
                if (translated[p.y()].src_line_num1!=-1)
                    if (!res.contains(translated[p.y()].src_line_num1)) res.append(translated[p.y()].src_line_num1) ;
                if (translated[p.y()].src_line_num2!=-1)
                    if (!res.contains(translated[p.y()].src_line_num2)) res.append(translated[p.y()].src_line_num2) ;
            }
            // Обработка стопов
            else
                for (const Command & cmd: translated[p.y()].commands)
                    if (allposes.indexOf(cmd.pos)==p.x()-COUNT_FREE_COLS)
                        if (!res.contains(cmd.src_line_num)) res.append(cmd.src_line_num) ;
        }
    return res ;
}

QList<QPoint> Model::getBinCellsBySrcRow(int row) const
{
    QList<QPoint> res ;
    for (int i=0; i<translated.size(); i++) {
        // Сначала обработка свободных значений
        if (translated[i].src_line_num1==row) res.append(QPoint(0,i)) ;
        if (translated[i].src_line_num2==row) res.append(QPoint(1,i)) ;
        // Потом обработка стопов
        for (const Command & cmd: translated[i].commands)
            if (cmd.src_line_num==row) res.append(QPoint(allposes.indexOf(cmd.pos)+COUNT_FREE_COLS,i)) ;
    }
    return res ;
}

bool Model::isBinaryRowTotalEmpty(int row) const
{
    if (translated.size()>row)
        return translated[row].str1.isEmpty() && translated[row].str2.isEmpty() &&
                translated[row].commands.empty() ;
    else
        return true ;
}

void Model::setRewriteRule(RewriteRule rule)
{
    this->rule = rule ;
}
