#ifndef MODELEXPORT_H
#define MODELEXPORT_H

#include "model.h"
#include <QMap>

class ModelExport
{
private:
    QMap<QString,QString> tpl ;
public:
    ModelExport(const QString &tplfile);
    QString getModelData(const Model & model) const ;
};

#endif // MODELEXPORT_H
