#ifndef REGISTRY_H
#define REGISTRY_H

#include <QObject>
#include "model.h"
#include "modelpointer.h"
#include "modeldelay.h"
#include <QWidget>
#include "qpythonexecutor.h"
#include "ascotaterminal.h"

class Registry : public QObject
{
    Q_OBJECT
private:
    QPythonExecutor * executor ;
    Model * model ;
    ModelPointer * modelpointer ;
    ModelDelay * modeldelay ;
    AscotaTerminal * terminal ;
    QWidget * control ;

public:
    explicit Registry(QObject *parent = nullptr);

    void registerExecutor(QPythonExecutor * value) ;
    void registerModel(Model * value) ;
    void registerModelPointer(ModelPointer * value) ;
    void registerModelDelay(ModelDelay * value) ;
    void registerTerminal(AscotaTerminal * value) ;
    void registerControlWidget(QWidget * value) ;

    QPythonExecutor * getExecutor() const ;
    Model * getModel() const ;
    ModelPointer * getModelPointer() const ;
    ModelDelay * getModelDelay() const ;
    AscotaTerminal * getTerminal() const ;
    QWidget * getControlWidget() const ;

signals:
    void startExecute(const QString & str, int startn) ;

};

Registry * getRegistry() ;

#endif // REGISTRY_H
