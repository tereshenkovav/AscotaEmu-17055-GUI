#include "registry.h"

Registry * registry = NULL ;

Registry::Registry(QObject *parent) : QObject(parent)
{

}

void Registry::registerExecutor(QPythonExecutor * value) {
    executor = value ;
}
void Registry::registerModel(Model * value) {
    model = value ;
}
void Registry::registerModelPointer(ModelPointer * value) {
    modelpointer = value ;
}
void Registry::registerModelDelay(ModelDelay * value) {
    modeldelay = value ;
}
void Registry::registerTerminal(AscotaTerminal * value) {
    terminal = value ;
}
void Registry::registerControlWidget(QWidget * value) {
    control = value ;
}

QPythonExecutor * Registry::getExecutor() const {
    return executor ;
}
Model * Registry::getModel() const {
    return model ;
}
ModelPointer * Registry::getModelPointer() const {
    return modelpointer ;
}
ModelDelay * Registry::getModelDelay() const {
    return modeldelay ;
}
AscotaTerminal * Registry::getTerminal() const {
    return terminal ;
}
QWidget * Registry::getControlWidget() const {
    return control ;
}

Registry * getRegistry() {
    if (registry==NULL) registry = new Registry() ;
    return registry ;
}
