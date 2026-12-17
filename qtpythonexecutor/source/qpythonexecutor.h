#ifndef QPYTHONEXECUTOR_H
#define QPYTHONEXECUTOR_H

#define PY_SSIZE_T_CLEAN
/* Конструкция undef и define нужна, чтобы заголовки Питона прошли через компилятор */
#undef slots
#include <Python.h>
#define slots
#include <QObject>

class QPythonExecutor : public QObject
{
    Q_OBJECT
private:
    PyObject *pModule ;
    PyObject *pResult ;
    QList<PyObject*> pArgValues ;
public:
    explicit QPythonExecutor(QObject *parent = nullptr);
    ~QPythonExecutor();
    void initPython() ;
    // Имя модуля должно передаваться констатной статической строкой, ссылки на data() не годятся
    void addCcModule(const char * cname, PyObject *(*initfunc)(void)) ;
    bool loadModule(const QString & modname) ;
    bool reloadModule(const QString & modname) ;
    void clearParams() ;
    bool addParamInt(int value) ;
    bool addParamString(const QString & value) ;
    bool addParamStringList(const QList<QString> & value) ;
    bool execFunctionWithParams(const QString & funcname) ;
    bool execFunctionWithoutParams(const QString & funcname) ;
    bool execProcedureWithoutParams(const QString & funcname) ;
    int getFuncResultAsInt() const ;
    bool getFuncResultAsBool() const;
    QList<QString> getFuncResultAsStringList() const ;
    QString getFuncResultAsString() const;
    QString getLastPythonError() const;
    void unloadModule() ;
signals:

};

#endif // QPYTHONEXECUTOR_H
