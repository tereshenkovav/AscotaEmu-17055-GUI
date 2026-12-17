#include "qcallbackpythonbutton.h"
#include <QVariant>
#include "logger.h"
#include "registry.h"

QCallbackPythonButton::QCallbackPythonButton(QObject *parent, QAbstractButton * button, const QString & funcname):QObject(parent) {
    this->funcname = funcname ;
    this->button = button ;
}

// Этот код нуждается в выделении логики обработки состояния и вызова функции,
// с последующим автотестом
void QCallbackPythonButton::callback() {

    if (button->isCheckable()) {
       if (button->property("autolocked").toBool())
           if (!button->isChecked()) {
               button->setChecked(true) ;
               return ;
           }
       if (!button->isChecked()) return ;
    }

    if (!getRegistry()->getExecutor()->execFunctionWithoutParams(funcname)) {
        getLogger()->writeStr("Ошибка вызова функции "+funcname);
        getLogger()->writeStr(getRegistry()->getExecutor()->getLastPythonError()) ;
    }
}

void QCallbackPythonButton::radio_callback() {
    if (!getRegistry()->getExecutor()->execFunctionWithoutParams(funcname)) {
        getLogger()->writeStr("Ошибка вызова функции "+funcname);
        getLogger()->writeStr(getRegistry()->getExecutor()->getLastPythonError()) ;
    }
}
