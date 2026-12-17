#ifndef ASCOTAPYBIND_H
#define ASCOTAPYBIND_H

#include <Python.h>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QRadioButton>
#include <QButtonGroup>
#include "qcallbackpythonbutton.h"
#include "ascotaterminal.h"
#include "model.h"
#include "modelpointer.h"
#include "modeldelay.h"
#include "logger.h"
#include "registry.h"

PyObject* ascota_getInputText(PyObject* self, PyObject* args)
{
    PyObject *code;
    if(PyArg_UnpackTuple(args, "", 1, 1, &code))
    {
        QLineEdit * input = getRegistry()->getControlWidget()->findChild<QLineEdit*>(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        if (input!=NULL)
            return PyUnicode_FromString(input->text().toUtf8().data()) ;
        else {
            getLogger()->writeStr("Не найдено поле ввода: "+QString::fromUtf8(PyUnicode_AsUTF8(code)));
            Py_RETURN_NONE;
        }
    }
    else
        Py_RETURN_NONE;
}

PyObject* ascota_setInputText(PyObject* self, PyObject* args)
{
    PyObject *code;
    PyObject *text;
    if(PyArg_UnpackTuple(args, "", 1, 2, &code,&text))
    {
        QLineEdit * input = getRegistry()->getControlWidget()->findChild<QLineEdit*>(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        if (input!=NULL)
            input->setText(QString::fromUtf8(PyUnicode_AsUTF8(text))) ;
        else
            getLogger()->writeStr("Не найдено поле ввода: "+QString::fromUtf8(PyUnicode_AsUTF8(code)));
    }
    Py_RETURN_NONE;
}

PyObject* ascota_getToggle(PyObject* self, PyObject* args)
{
    PyObject *code;
    if(PyArg_UnpackTuple(args, "", 1, 1, &code))
    {
        QPushButton * btn = getRegistry()->getControlWidget()->findChild<QPushButton*>(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        if (btn!=NULL)
            return btn->isChecked()?Py_True:Py_False ;
        else {
            getLogger()->writeStr("Не найдена кнопка: "+QString::fromUtf8(PyUnicode_AsUTF8(code)));
            Py_RETURN_NONE;
        }
    }
    else
        Py_RETURN_NONE;
}

PyObject* ascota_setToggle(PyObject* self, PyObject* args)
{
    PyObject *code;
    PyObject *toggled;
    if(PyArg_UnpackTuple(args, "", 1, 2, &code,&toggled))
    {
        QPushButton * btn = getRegistry()->getControlWidget()->findChild<QPushButton*>(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        if (btn!=NULL)
            btn->setChecked(toggled==Py_True) ;
        else
            getLogger()->writeStr("Не найдена кнопка: "+QString::fromUtf8(PyUnicode_AsUTF8(code)));
    }
    Py_RETURN_NONE;
}

PyObject* ascota_setEnable(PyObject* self, PyObject* args)
{
    PyObject *code;
    PyObject *enabled;
    if(PyArg_UnpackTuple(args, "", 1, 2, &code,&enabled))
    {
        QPushButton * btn = getRegistry()->getControlWidget()->findChild<QPushButton*>(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        if (btn!=NULL)
            btn->setEnabled(enabled==Py_True) ;
        else
            getLogger()->writeStr("Не найдена кнопка: "+QString::fromUtf8(PyUnicode_AsUTF8(code)));
    }
    Py_RETURN_NONE;
}

PyObject* ascota_selectRadioButton(PyObject* self, PyObject* args)
{
    PyObject *code;
    PyObject *num;
    if(PyArg_UnpackTuple(args, "", 1, 2, &code, &num))
    {
        QButtonGroup * group = getRegistry()->getControlWidget()->findChild<QButtonGroup*>(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        if (group!=NULL)
            group->buttons()[PyLong_AsLong(num)]->setChecked(true) ;
        else
            getLogger()->writeStr("Не найдена радиогруппа: "+QString::fromUtf8(PyUnicode_AsUTF8(code)));
    };
    Py_RETURN_NONE;
}

PyObject* ascota_getSelectedRadioButton(PyObject* self, PyObject* args)
{
    PyObject *code;
    if(PyArg_UnpackTuple(args, "", 1, 1, &code))
    {
        QButtonGroup * group = getRegistry()->getControlWidget()->findChild<QButtonGroup*>(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        if (group!=NULL) {
            for (int i=0; i<group->buttons().size(); i++)
                if (group->buttons()[i]->isChecked()) return PyLong_FromLong(i) ;
            Py_RETURN_NONE ;
        }
        else {
            getLogger()->writeStr("Не найдена радиогруппа: "+QString::fromUtf8(PyUnicode_AsUTF8(code)));
            Py_RETURN_NONE;
        }
    }
    else
        Py_RETURN_NONE;
}

PyObject* ascota_addLabel(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    PyObject *caption;
    if(PyArg_UnpackTuple(args, "", 1, 3, &x,&y,&caption))
    {
        QLabel * lab = new QLabel(getRegistry()->getControlWidget()) ;
        lab->setGeometry(PyLong_AsLong(x),PyLong_AsLong(y),300,30) ;
        lab->setText(QString::fromUtf8(PyUnicode_AsUTF8(caption))) ;
        lab->setProperty("cssclass","ascota") ;
        lab->show() ;
        lab->adjustSize() ;
        Py_RETURN_NONE;
    }
    else
        Py_RETURN_NONE;
}

PyObject* ascota_addButton(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    PyObject *w;
    PyObject *h;
    PyObject *caption;
    PyObject *event;
    PyObject *code;
    PyObject *v1;
    PyObject *v2 = NULL;
    if(PyArg_UnpackTuple(args, "", 1, 7, &x,&y,&w,&h,&caption, &v1, &v2))
    {
        if (v2==NULL) {
            code = NULL ;
            event = v1 ;
        }
        else {
            code = v1 ;
            event = v2 ;
        }
        QPushButton * btn = new QPushButton(getRegistry()->getControlWidget()) ;
        btn->setGeometry(PyLong_AsLong(x),PyLong_AsLong(y),PyLong_AsLong(w),PyLong_AsLong(h)) ;
        btn->setText(QString::fromUtf8(PyUnicode_AsUTF8(caption))) ;
        btn->setProperty("cssclass","ascota") ;
        if (code!=NULL) btn->setObjectName(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        btn->show() ;
        QCallbackPythonButton * callback = new QCallbackPythonButton(getRegistry()->getControlWidget(),btn,QString::fromUtf8(PyUnicode_AsUTF8(event))) ;
        QObject::connect(btn,SIGNAL(clicked()),callback,SLOT(callback())) ;
        Py_RETURN_NONE;
    }
    else
        Py_RETURN_NONE;
}

PyObject* ascota_addToggleButton(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    PyObject *w;
    PyObject *h;
    PyObject *code;
    PyObject *caption;
    PyObject *event;
    if(PyArg_UnpackTuple(args, "", 1, 7, &x,&y,&w,&h,&caption,&code,&event))
    {
        QPushButton * btn = new QPushButton(getRegistry()->getControlWidget()) ;
        btn->setGeometry(PyLong_AsLong(x),PyLong_AsLong(y),PyLong_AsLong(w),PyLong_AsLong(h)) ;
        btn->setText(QString::fromUtf8(PyUnicode_AsUTF8(caption))) ;
        btn->setProperty("cssclass","ascota") ;
        btn->setCheckable(true) ;
        btn->setProperty("togglebutton","true") ;
        btn->setProperty("autolocked",false) ;
        btn->setObjectName(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        btn->show() ;
        QCallbackPythonButton * callback = new QCallbackPythonButton(getRegistry()->getControlWidget(),btn,QString::fromUtf8(PyUnicode_AsUTF8(event))) ;
        QObject::connect(btn,SIGNAL(clicked()),callback,SLOT(callback())) ;
        Py_RETURN_NONE;
    }
    else
        Py_RETURN_NONE;
}

// Полный дубль с кодом выше, кроме свойства autolocked
PyObject* ascota_addToggleButtonAutoLocked(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    PyObject *w;
    PyObject *h;
    PyObject *code;
    PyObject *caption;
    PyObject *event;
    if(PyArg_UnpackTuple(args, "", 1, 7, &x,&y,&w,&h,&caption,&code,&event))
    {
        QPushButton * btn = new QPushButton(getRegistry()->getControlWidget()) ;
        btn->setGeometry(PyLong_AsLong(x),PyLong_AsLong(y),PyLong_AsLong(w),PyLong_AsLong(h)) ;
        btn->setText(QString::fromUtf8(PyUnicode_AsUTF8(caption))) ;
        btn->setProperty("cssclass","ascota") ;
        btn->setCheckable(true) ;
        btn->setProperty("togglebutton","true") ;
        btn->setProperty("autolocked",true) ;
        btn->setObjectName(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        btn->show() ;
        QCallbackPythonButton * callback = new QCallbackPythonButton(getRegistry()->getControlWidget(),btn,QString::fromUtf8(PyUnicode_AsUTF8(event))) ;
        QObject::connect(btn,SIGNAL(clicked()),callback,SLOT(callback())) ;
        Py_RETURN_NONE;
    }
    else
        Py_RETURN_NONE;
}

PyObject* ascota_addInput(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    PyObject *w;
    PyObject *h;
    PyObject *text;
    PyObject *code;
    if(PyArg_UnpackTuple(args, "", 1, 6, &x,&y,&w,&h,&text, &code))
    {
        QLineEdit * edit = new QLineEdit(getRegistry()->getControlWidget()) ;
        edit->setGeometry(PyLong_AsLong(x),PyLong_AsLong(y),PyLong_AsLong(w),PyLong_AsLong(h)) ;
        edit->setText(QString::fromUtf8(PyUnicode_AsUTF8(text))) ;
        edit->setObjectName(QString::fromUtf8(PyUnicode_AsUTF8(code))) ;
        edit->setProperty("cssclass","ascota") ;
        edit->show() ;
        Py_RETURN_NONE;
    }
    else
        Py_RETURN_NONE;
}

void addRadionButtonsByList(QList<PyObject*> list, const QString & groupname, int x, int y, PyObject * event) {
    QButtonGroup *bgroup = new QButtonGroup(getRegistry()->getControlWidget());
    bgroup->setObjectName(groupname) ;
    for (int i=0; i<list.size(); i++) {
        QRadioButton* rb0 = new QRadioButton(getRegistry()->getControlWidget()) ;
        rb0->setGeometry(x,y+20*i,18,18) ;
        rb0->setText(QString::fromUtf8(PyUnicode_AsUTF8(list[i]))) ;
        rb0->setChecked(i==0) ;
        rb0->setProperty("cssclass","ascota") ;
        bgroup->addButton(rb0) ;
        rb0->show() ;
        rb0->adjustSize() ;
        if (event!=NULL) {
            QCallbackPythonButton * callback = new QCallbackPythonButton(getRegistry()->getControlWidget(),rb0,QString::fromUtf8(PyUnicode_AsUTF8(event))) ;
            QObject::connect(rb0,SIGNAL(clicked()),callback,SLOT(radio_callback())) ;
        }
    }
}

PyObject* ascota_addRadioButtons2(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    PyObject *caption0;
    PyObject *caption1;
    PyObject *group;
    PyObject *event = NULL;
    if(PyArg_UnpackTuple(args, "", 1, 6, &x,&y,&caption0,&caption1,&group,&event))
    {
        QList<PyObject*>list ;
        list << caption0 << caption1 ;
        addRadionButtonsByList(list,QString::fromUtf8(PyUnicode_AsUTF8(group)),PyLong_AsLong(x),PyLong_AsLong(y),event) ;
        Py_RETURN_NONE;
    }
    else
        Py_RETURN_NONE;
}

PyObject* ascota_addRadioButtons3(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    PyObject *caption0;
    PyObject *caption1;
    PyObject *caption2;
    PyObject *group;
    PyObject *event = NULL;
    if(PyArg_UnpackTuple(args, "", 1, 7, &x,&y,&caption0,&caption1,&caption2,&group,&event))
    {
        QList<PyObject*>list ;
        list << caption0 << caption1 << caption2 ;
        addRadionButtonsByList(list,QString::fromUtf8(PyUnicode_AsUTF8(group)),PyLong_AsLong(x),PyLong_AsLong(y),event) ;
        Py_RETURN_NONE;
    }
    else
        Py_RETURN_NONE;
}

PyObject* ascota_setLineValues(PyObject* self, PyObject* args)
{
    PyObject *num;
    PyObject *str1;
    PyObject *str2;
    if(PyArg_UnpackTuple(args, "", 1, 3, &num,&str1,&str2))
        getRegistry()->getModel()->setLineValues(PyLong_AsLong(num), QString::fromUtf8(PyUnicode_AsUTF8(str1)),
                             QString::fromUtf8(PyUnicode_AsUTF8(str2))) ;

    Py_RETURN_NONE;
}

PyObject* ascota_setRewriteRule(PyObject* self, PyObject* args) {
    PyObject *code ;
    if(PyArg_UnpackTuple(args, "", 1, 1, &code))
        getRegistry()->getModel()->setRewriteRule(RewriteRule(PyLong_AsLong(code))) ;
    Py_RETURN_NONE;
}

PyObject* ascota_addStops(PyObject* self, PyObject* args)
{
    PyObject *num;
    PyObject *cmd;
    if(PyArg_UnpackTuple(args, "", 1, 2, &num,&cmd)) {
        QList<QString> list ;
        list.append(QString::fromUtf8(PyUnicode_AsUTF8(cmd))) ;
        getRegistry()->getModel()->addTranslatedAt(PyLong_AsLong(num),list) ;
        getLogger()->writeStringList(getRegistry()->getModel()->getMessages());
    }

    Py_RETURN_NONE;
}

PyObject* ascota_addStopsArray(PyObject* self, PyObject* args)
{
    PyObject *num;
    PyObject *cmds;
    if(PyArg_UnpackTuple(args, "", 1, 2, &num,&cmds)) {
        QList<QString> list ;
        for (int i=0; i<PyList_Size(cmds) ;i++)
            list.append(QString::fromUtf8(PyUnicode_AsUTF8(PyList_GetItem(cmds,i)))) ;
        getRegistry()->getModel()->addTranslatedAt(PyLong_AsLong(num),list) ;
        getLogger()->writeStringList(getRegistry()->getModel()->getMessages());
    }

    Py_RETURN_NONE;
}

PyObject* ascota_getStopsArray(PyObject* self, PyObject* args)
{
    PyObject *num;
    PyObject *res;

    if(PyArg_UnpackTuple(args, "", 1, 1, &num)) {
        QList<QString> list = getRegistry()->getModel()->getTranslatedSrc(PyLong_AsLong(num)) ;
        res = PyList_New(list.size());
        for (int i=0; i<list.size(); i++)
            PyList_SetItem(res,i,PyUnicode_FromString(list[i].toUtf8().data())) ;
    }
    else
        res = PyList_New(0);

    return res;
}

PyObject* ascota_getLineValue1(PyObject* self, PyObject* args)
{
    PyObject *num;
    PyObject *res;
    if(PyArg_UnpackTuple(args, "", 1, 1, &num))
        res = PyUnicode_FromString(getRegistry()->getModel()->getLineValue1(PyLong_AsLong(num)).toUtf8().data()) ;
    else
        res = PyUnicode_FromString("");
    return res;
}

PyObject* ascota_getLineValue2(PyObject* self, PyObject* args)
{
    PyObject *num;
    PyObject *res;
    if(PyArg_UnpackTuple(args, "", 1, 1, &num))
        res = PyUnicode_FromString(getRegistry()->getModel()->getLineValue2(PyLong_AsLong(num)).toUtf8().data()) ;
    else
        res = PyUnicode_FromString("");
    return res;
}

PyObject* ascota_writeLog(PyObject* self, PyObject* args)
{
    PyObject *str;
    if(PyArg_UnpackTuple(args, "", 1, 1, &str))
        getLogger()->writeStr(QString::fromUtf8(PyUnicode_AsUTF8(str)));
    Py_RETURN_NONE ;

}

PyObject* ascota_setColor(PyObject* self, PyObject* args)
{
    PyObject *color;
    if(PyArg_UnpackTuple(args, "", 1, 1, &color))
        getRegistry()->getTerminal()->setColor(PyLong_AsLong(color)) ;
    Py_RETURN_NONE;
}

PyObject* ascota_setPos(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    if(PyArg_UnpackTuple(args, "", 1, 2, &x, &y))
        getRegistry()->getTerminal()->setPos(PyLong_AsLong(x), PyLong_AsLong(y)) ;
    Py_RETURN_NONE;
}

PyObject* ascota_getPosX(PyObject* self, PyObject* args)
{
    return PyLong_FromLong(getRegistry()->getTerminal()->getPos().x()) ;
}

PyObject* ascota_getPosY(PyObject* self, PyObject* args)
{
    return PyLong_FromLong(getRegistry()->getTerminal()->getPos().y()) ;
}

PyObject* ascota_printText(PyObject* self, PyObject* args)
{
    PyObject *str;
    if(PyArg_UnpackTuple(args, "", 1, 1, &str))
        getRegistry()->getTerminal()->printText(QString::fromUtf8(PyUnicode_AsUTF8(str))) ;
    Py_RETURN_NONE;
}

PyObject* ascota_printTextEx(PyObject* self, PyObject* args)
{
    PyObject *x;
    PyObject *y;
    PyObject *color;
    PyObject *str;
    if(PyArg_UnpackTuple(args, "", 1, 4, &x,&y,&color,&str))
        getRegistry()->getTerminal()->printTextEx(PyLong_AsLong(x), PyLong_AsLong(y), PyLong_AsLong(color),
                              QString::fromUtf8(PyUnicode_AsUTF8(str))) ;
    Py_RETURN_NONE;
}

PyObject* ascota_setFont(PyObject* self, PyObject* args)
{
    PyObject *str;
    QString msg ;
    if(PyArg_UnpackTuple(args, "", 1, 1, &str))
        if (!getRegistry()->getTerminal()->setFont(QString::fromUtf8(PyUnicode_AsUTF8(str)),&msg)) {
            getLogger()->writeStr("Не удалось установить шрифт "+QString::fromUtf8(PyUnicode_AsUTF8(str))) ;
            getLogger()->writeStr("Создан шрифт "+msg) ;
        }
    Py_RETURN_NONE;
}

PyObject* ascota_setTerminalWidth(PyObject* self, PyObject* args)
{
    PyObject *w;
    if(PyArg_UnpackTuple(args, "", 1, 1, &w))
        getRegistry()->getTerminal()->setTerminalWidth(PyLong_AsLong(w)) ;
    Py_RETURN_NONE;
}

PyObject* ascota_setSymbolWidth(PyObject* self, PyObject* args)
{
    PyObject *w;
    if(PyArg_UnpackTuple(args, "", 1, 1, &w))
        getRegistry()->getTerminal()->setSymbolWidth(PyLong_AsLong(w)) ;
    Py_RETURN_NONE;
}

PyObject* ascota_setSymbolHeight(PyObject* self, PyObject* args)
{
    PyObject *h;
    if(PyArg_UnpackTuple(args, "", 1, 1, &h))
        getRegistry()->getTerminal()->setSymbolHeight(PyLong_AsLong(h)) ;
    Py_RETURN_NONE;
}

PyObject* ascota_setExecuteDelay(PyObject* self, PyObject* args)
{
    PyObject *v;
    if(PyArg_UnpackTuple(args, "", 1, 1, &v))
        getRegistry()->getModelDelay()->setExecuteDelay(PyLong_AsLong(v)) ;
    Py_RETURN_NONE;
}

PyObject* ascota_setNextDelay(PyObject* self, PyObject* args)
{
    PyObject *v;
    if(PyArg_UnpackTuple(args, "", 1, 1, &v))
        getRegistry()->getModelDelay()->setOnceDelay(PyLong_AsLong(v)) ;
    Py_RETURN_NONE;
}

PyObject* ascota_startExecute(PyObject* self, PyObject* args)
{
    PyObject *str;
    PyObject *startn = NULL;
    if(PyArg_UnpackTuple(args, "", 1, 2, &str, &startn)) {
        int n = 0 ;
        if (startn!=NULL) n=PyLong_AsLong(startn) ;
        emit getRegistry()->startExecute(QString::fromUtf8(PyUnicode_AsUTF8(str)),n) ;
    }
    Py_RETURN_NONE;
}

PyObject* ascota_getDirection(PyObject* self, PyObject* args)
{
    return PyLong_FromLong(getRegistry()->getModelPointer()->getDirection());
}

PyObject* ascota_setDirection(PyObject* self, PyObject* args)
{
    PyObject *v;
    if(PyArg_UnpackTuple(args, "", 1, 1, &v)) {
        int dir = PyLong_AsLong(v) ;
        if ((dir<-1)||(dir>1))
            getLogger()->writeStr("Некорректное значение для setDirection: "+QString::number(dir));
        else
            getRegistry()->getModelPointer()->setDirection(dir) ;
    }
    Py_RETURN_NONE;
}

static struct PyMethodDef methods[] = {
    { "getInputText", ascota_getInputText, METH_VARARGS, "Get input text"},
    { "setInputText", ascota_setInputText, METH_VARARGS, "Set input text"},
    { "getToggle", ascota_getToggle, METH_VARARGS, "Get toggle state"},
    { "setToggle", ascota_setToggle, METH_VARARGS, "Set toggle state"},
    { "setEnable", ascota_setEnable, METH_VARARGS, "Set enable state"},
    { "writeLog", ascota_writeLog, METH_VARARGS, "Write log"},
    { "addLabel", ascota_addLabel, METH_VARARGS, "Add label"},
    { "addButton", ascota_addButton, METH_VARARGS, "Add button"},
    { "addToggleButton", ascota_addToggleButton, METH_VARARGS, "Add toggle button"},
    { "addToggleButtonAutoLocked", ascota_addToggleButtonAutoLocked, METH_VARARGS, "Add toggle button auto locked"},
    { "addInput", ascota_addInput, METH_VARARGS, "Add input"},
    { "addRadioButtons2", ascota_addRadioButtons2, METH_VARARGS, "Add radio buttons 2"},
    { "addRadioButtons3", ascota_addRadioButtons3, METH_VARARGS, "Add radio buttons 3"},
    { "selectRadioButton", ascota_selectRadioButton, METH_VARARGS, "Select radio button"},
    { "getSelectedRadioButton", ascota_getSelectedRadioButton, METH_VARARGS, "Get selected radio button"},
    { "setLineValues", ascota_setLineValues, METH_VARARGS, "Set line values"},
    { "setRewriteRule", ascota_setRewriteRule, METH_VARARGS, "Set rewrite rule"},
    { "addStops", ascota_addStops, METH_VARARGS, "Add one stop"},
    { "addStopsArray", ascota_addStopsArray, METH_VARARGS, "Add array stops"},
    { "getStopsArray", ascota_getStopsArray, METH_VARARGS, "Get array stops"},
    { "getLineValue1", ascota_getLineValue1, METH_VARARGS, "Get line value 1"},
    { "getLineValue2", ascota_getLineValue2, METH_VARARGS, "Get line value 2"},
    { "printText", ascota_printText, METH_VARARGS, "Print text"},
    { "printTextEx", ascota_printTextEx, METH_VARARGS, "Print text ex"},
    { "setColor", ascota_setColor, METH_VARARGS, "Set color"},
    { "setPos", ascota_setPos, METH_VARARGS, "Set pos"},
    { "getPosX", ascota_getPosX, METH_VARARGS, "Get X pos"},
    { "getPosY", ascota_getPosY, METH_VARARGS, "Get Y pos"},
    { "setFont", ascota_setFont, METH_VARARGS, "Set font"},
    { "setTerminalWidth", ascota_setTerminalWidth, METH_VARARGS, "Set terminal width"},
    { "setSymbolWidth", ascota_setSymbolWidth, METH_VARARGS, "Set symbol width"},
    { "setSymbolHeight", ascota_setSymbolHeight, METH_VARARGS, "Set symbol height"},
    { "setExecuteDelay", ascota_setExecuteDelay, METH_VARARGS, "Set execute delay"},
    { "setNextDelay", ascota_setNextDelay, METH_VARARGS, "Set next delay"},
    { "startExecute", ascota_startExecute, METH_VARARGS, "Start execute"},
    { "getDirection", ascota_getDirection, METH_VARARGS, "Get direction"},
    { "setDirection", ascota_setDirection, METH_VARARGS, "Set direction"},
    { NULL, NULL, 0, NULL }
};

static struct PyModuleDef modDef = {
    PyModuleDef_HEAD_INIT, "Ascota", NULL, -1, methods,
    NULL, NULL, NULL, NULL
};

PyObject* Init_AscotaModule(void)
{
    return PyModule_Create(&modDef);
}

#endif // ASCOTAPYBIND_H
