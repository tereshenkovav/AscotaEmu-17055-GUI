#ifndef GUIHELPER_H
#define GUIHELPER_H
#include <QString>
#include <QWidget>
#include <QJsonObject>

class GUIHelper
{
public:
    GUIHelper();
    static bool confirm(QWidget * parent, const QString &msg, const QString & header="")  ;
    static QJsonObject WidgetGeomToJsonObject(QWidget * widget) ;
    static void setJsonObjectToWidgetGeom(const QJsonObject & object, QWidget * widget) ;
};

#endif // GUIHELPER_H
