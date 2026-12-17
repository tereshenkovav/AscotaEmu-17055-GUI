#ifndef MODEL_H
#define MODEL_H

#include <QObject>
#include <QString>
#include <QList>
#include <optional>
#include <QPoint>
#include "command.h"

struct TranslatedLine {
    QString str1 ;
    int src_line_num1 ;
    QString str2 ;
    int src_line_num2 ;
    QList<Command> commands ;
    static TranslatedLine newEmptyLine();
};

enum class RewriteRule { Allow, AllowIfEqual, Deny } ;

class Model: public QObject
{
    Q_OBJECT
private:

    QString src ;
    QList<QString> lines ;
    QList<TranslatedLine> translated ;
    QList<int> allposes ;
    QList<QString> messages ;
    int current_src_num ;
    RewriteRule rule ;
public:
    Model();
    static int CountFreeCols() ;
    void setFromText(const QString & text) ;
    int getLinesCount() const ;
    QString getLine(int i) const ;
    QString getSrc() const ;
    void setCurrentSrcNum(int v) ;
    void clearTranslated() ;
    void addTranslatedAt(int num, const QList<QString> & list) ;
    void setLineValues(int num, const QString & str1, const QString & str2) ;
    int getTranslatedCount() const ;
    int getAllPosesCount() const ;
    int getPoseAt(int i) const ;
    QString getTranslatedByPos(int i, int pos) const ;
    QString getLineValue1(int i) const ;
    QString getLineValue2(int i) const ;
    QList<QString> getTranslatedSrc(int i) const ;
    const QList<QString> & getMessages() const ;
    QList<int> getSrcRowsByBinCells(const QList<QPoint> & bincells) const ;
    QList<QPoint> getBinCellsBySrcRow(int row) const ;
    bool isBinaryRowTotalEmpty(int row) const ;
    void setRewriteRule(RewriteRule rule) ;
};

#endif // MODEL_H
