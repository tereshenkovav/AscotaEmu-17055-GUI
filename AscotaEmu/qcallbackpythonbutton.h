#ifndef QCALLBACKPYTHONBUTTON_H
#define QCALLBACKPYTHONBUTTON_H

#include <QObject>
#include <QPushButton>

class QCallbackPythonButton : public QObject {
    Q_OBJECT

private:
    QString funcname ;
    QAbstractButton * button ;
public:
    explicit QCallbackPythonButton(QObject *parent, QAbstractButton * button, const QString & funcname) ;

public slots:
    void callback() ;
    void radio_callback() ;
};

#endif // QCALLBACKPYTHONBUTTON_H
