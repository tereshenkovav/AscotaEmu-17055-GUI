#include "modelexport.h"
#include "helper.h"
#include <QFile>

ModelExport::ModelExport(const QString &tplfile)
{
    if (!QFile::exists(tplfile)) {
        tpl["data"]=QString("%1") ;
    }
    else {
        QStringList lines = Helper::readAllText(tplfile).split("\r\n") ;

        for (const QString & str: lines) {
            QStringList tmp = str.split("=") ;
            if (tmp.length()>1) tpl[tmp[0]]=str.mid(tmp[0].length()+1).replace("\\r","\r").replace("\\n","\n") ;
        }
    }
}

QString ModelExport::getModelData(const Model &model) const
{
    QString res = tpl["docstart"] ;
    for (int i=0; i<model.getTranslatedCount(); i++)
        if (!model.isBinaryRowTotalEmpty(i)) {
            res+=tpl["rowstart"] ;
            res+=tpl["data"].arg(model.getLineValue1(i)) ;
            res+=tpl["data"].arg(model.getLineValue2(i)) ;
            for (int j=0; j<model.getAllPosesCount(); j++)
                res+=tpl["data"].arg(model.getTranslatedByPos(i,model.getPoseAt(j))) ;
            res+=tpl["rowfinish"] ;
        }
    res+=tpl["docfinish"] ;
    return res ;
}
