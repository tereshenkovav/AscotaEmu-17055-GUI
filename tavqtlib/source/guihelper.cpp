#include "guihelper.h"

#include <QMessageBox>

GUIHelper::GUIHelper()
{

}

bool GUIHelper::confirm(QWidget * parent, const QString &msg, const QString & header)
{
    QMessageBox msgbox(QMessageBox::Question,
                (header!="")?header:"Подтверждение",msg,
                QMessageBox::Yes | QMessageBox::No,
                parent);
    msgbox.setButtonText(QMessageBox::Yes, "Да");
    msgbox.setButtonText(QMessageBox::No, "Нет");
    return (msgbox.exec() == QMessageBox::Yes) ;
}

QJsonObject GUIHelper::WidgetGeomToJsonObject(QWidget *widget)
{
    QJsonObject object ;
    object["x"]=widget->geometry().x() ;
    object["y"]=widget->geometry().y() ;
    object["w"]=widget->geometry().width() ;
    object["h"]=widget->geometry().height() ;
    return object ;
}

void GUIHelper::setJsonObjectToWidgetGeom(const QJsonObject &object, QWidget *widget)
{
    widget->setGeometry(object["x"].toInt(),object["y"].toInt(),
            object["w"].toInt(),object["h"].toInt()) ;
}


