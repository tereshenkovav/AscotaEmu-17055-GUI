#include "qpythonexecutor.h"
#include <QRandomGenerator>
#include <QDir>
#include <QFile>

QPythonExecutor::QPythonExecutor(QObject *parent) : QObject(parent)
{
}

QPythonExecutor::~QPythonExecutor()
{
    unloadModule() ;
}

void QPythonExecutor::initPython()
{
    Py_Initialize();
    pResult=NULL ;
    pModule=NULL ;
}

void QPythonExecutor::addCcModule(const char * cname, PyObject *(*initfunc)())
{
    PyImport_AppendInittab(cname, initfunc);
}

bool QPythonExecutor::loadModule(const QString & modname)
{
    PyObject * pName = PyUnicode_DecodeFSDefault(modname.toLocal8Bit().data());
    pModule = PyImport_Import(pName);
    Py_XDECREF(pName);

    return (pModule!=NULL);
}

bool QPythonExecutor::reloadModule(const QString & modname)
{
    // Перезагрузка модуля идем по двум путям:
    // Если ранее была ошибка загрузки или перезагрузки модуля, то нужно попытаться загрузить модуль с нуля,
    // и если получилось - перезагрузить его.
    // Если же ошибки не было, то просто пытаемся перезагружать модуль.
    // Дополнительная перезагрузка нужна, потому что при загрузке после сбоя
    // модуль загружался, но использовал старый код.
    if (pModule == NULL) {
      if (!loadModule(modname)) return false ;
      pModule = PyImport_ReloadModule(pModule) ;
      return true ; // Мы уверены, что модуль правильно перезагружен, после loadModule()
    }
    else {
      pModule = PyImport_ReloadModule(pModule) ;
      return (pModule!=NULL); // Проверяем корректность перезагрузки
    }

}

void QPythonExecutor::clearParams()
{
    pArgValues.clear() ;
}

bool QPythonExecutor::addParamInt(int value)
{
    PyObject * pValue = PyLong_FromLong(value) ;
    if (pValue==NULL) return false ;
    pArgValues.append(pValue) ;
    return true ;
}

bool QPythonExecutor::addParamStringList(const QList<QString> &value)
{
    PyObject * pValue = PyList_New(value.count()) ;
    if (pValue==NULL) return false ;
    for (int i=0; i<value.count(); i++)
        PyList_SetItem(pValue,i,PyUnicode_FromString(value[i].toUtf8().data())) ;
    pArgValues.append(pValue) ;
    return true ;
}

bool QPythonExecutor::addParamString(const QString & value)
{
    PyObject * pValue = PyUnicode_FromString(value.toUtf8().data()) ;
    if (pValue==NULL) return false ;
    pArgValues.append(pValue) ;
    return true ;
}

bool QPythonExecutor::execFunctionWithParams(const QString & funcname)
{
    PyObject * pFunc = PyObject_GetAttrString(pModule, funcname.toLocal8Bit().data());

    if (pFunc && PyCallable_Check(pFunc)) {
        PyObject * pArgs = PyTuple_New(pArgValues.count());
        for (int i=0; i<pArgValues.count(); i++)
            PyTuple_SetItem(pArgs, i, pArgValues[i]);
        Py_XDECREF(pResult) ;
        pResult = PyObject_CallObject(pFunc, pArgs);

        Py_XDECREF(pFunc);
        // По неясной причине, эта строка разрушает программу в некоторых случаях. Оставим пока утечку памяти
        //Py_DECREF(pArgs) ;
        return (pResult != NULL) ;
    }
    else {
        Py_XDECREF(pFunc);
        return false ;
    }
}

bool QPythonExecutor::execFunctionWithoutParams(const QString & funcname)
{
    PyObject * pFunc = PyObject_GetAttrString(pModule, funcname.toLocal8Bit().data());

    if (pFunc && PyCallable_Check(pFunc)) {
        Py_XDECREF(pResult) ;
        pResult = PyObject_CallObject(pFunc, NULL);
        Py_XDECREF(pFunc);
        return (pResult != NULL) ;
    }
    else {
        Py_XDECREF(pFunc);
        return false ;
    }
}

bool QPythonExecutor::execProcedureWithoutParams(const QString &funcname)
{
    PyObject * pFunc = PyObject_GetAttrString(pModule, funcname.toLocal8Bit().data());

    if (pFunc && PyCallable_Check(pFunc)) {
        PyObject_CallObject(pFunc, NULL);
        Py_XDECREF(pFunc);
        return true ;
    }
    else {
        Py_XDECREF(pFunc);
        return false ;
    }
}

int QPythonExecutor::getFuncResultAsInt() const
{
    return PyLong_AsLong(pResult) ;
}

bool QPythonExecutor::getFuncResultAsBool() const
{
    if (PyBool_Check(pResult)) return (pResult==Py_True) ; else return Py_False ;
}

QList<QString> QPythonExecutor::getFuncResultAsStringList() const
{
    QList<QString> res ;
    for (int i=0; i<PyList_Size(pResult); i++)
        res.append(QString::fromUtf8(PyUnicode_AsUTF8(PyList_GetItem(pResult,i)))) ;
    return res ;
}

QString QPythonExecutor::getFuncResultAsString() const
{
    return QString::fromUtf8(PyUnicode_AsUTF8(pResult)) ;
}

QString QPythonExecutor::getLastPythonError() const {

    PyObject *ptype, *pvalue, *ptraceback;
    PyErr_Fetch(&ptype, &pvalue, &ptraceback);

    PyObject *type_str = PyObject_Str(ptype);
    QString str = QString::fromUtf8(PyUnicode_AsUTF8(type_str)) ;
    Py_XDECREF(type_str) ;

    PyErr_NormalizeException(&ptype, &pvalue, &ptraceback);

    QString lineinfo = "" ;
    if (ptraceback!=NULL) {
       lineinfo+=("\nlineno runtime: "+QString::number(PyLong_AsLong(PyObject_GetAttrString(ptraceback, "tb_lineno"))));
    }
    if (pvalue!=NULL) {
       lineinfo+=("\nlineno syntax: "+QString::number(PyLong_AsLong(PyObject_GetAttrString(pvalue, "lineno"))));
    }

    QString res = str+"\n"+QString::fromUtf8(PyUnicode_AsUTF8(PyObject_Repr(pvalue)))+lineinfo ;

    Py_XDECREF(ptype);
    Py_XDECREF(pvalue);
    Py_XDECREF(ptraceback);

    return res ;
}

void QPythonExecutor::unloadModule()
{
    Py_XDECREF(pResult) ;
    Py_XDECREF(pModule) ;
}
