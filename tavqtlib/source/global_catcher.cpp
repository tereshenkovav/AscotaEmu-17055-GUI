#include "global_catcher.h"
#include <Windows.h>
#include <QDateTime>
#include <QFile>
#include <QDir>

QString logheader = "" ;
QString startdtstr = "" ;
QString logdir = "" ;
QString appname = "" ;

const char * exceptionNameByCode(unsigned long code) {
    if (code==EXCEPTION_ACCESS_VIOLATION) return           "EXCEPTION_ACCESS_VIOLATION" ;
    if (code==EXCEPTION_ARRAY_BOUNDS_EXCEEDED) return      "EXCEPTION_ARRAY_BOUNDS_EXCEEDED" ;
    if (code==EXCEPTION_BREAKPOINT) return                 "EXCEPTION_BREAKPOINT" ;
    if (code==EXCEPTION_DATATYPE_MISALIGNMENT) return      "EXCEPTION_DATATYPE_MISALIGNMENT" ;
    if (code==EXCEPTION_FLT_DENORMAL_OPERAND) return       "EXCEPTION_FLT_DENORMAL_OPERAND" ;
    if (code==EXCEPTION_FLT_DIVIDE_BY_ZERO) return         "EXCEPTION_FLT_DIVIDE_BY_ZERO" ;
    if (code==EXCEPTION_FLT_INEXACT_RESULT) return         "EXCEPTION_FLT_INEXACT_RESULT" ;
    if (code==EXCEPTION_FLT_INVALID_OPERATION) return      "EXCEPTION_FLT_INVALID_OPERATION" ;
    if (code==EXCEPTION_FLT_OVERFLOW) return               "EXCEPTION_FLT_OVERFLOW" ;
    if (code==EXCEPTION_FLT_STACK_CHECK) return            "EXCEPTION_FLT_STACK_CHECK" ;
    if (code==EXCEPTION_FLT_UNDERFLOW) return              "EXCEPTION_FLT_UNDERFLOW" ;
    if (code==EXCEPTION_ILLEGAL_INSTRUCTION) return        "EXCEPTION_ILLEGAL_INSTRUCTION" ;
    if (code==EXCEPTION_IN_PAGE_ERROR) return              "EXCEPTION_IN_PAGE_ERROR" ;
    if (code==EXCEPTION_INT_DIVIDE_BY_ZERO) return         "EXCEPTION_INT_DIVIDE_BY_ZERO" ;
    if (code==EXCEPTION_INT_OVERFLOW) return               "EXCEPTION_INT_OVERFLOW" ;
    if (code==EXCEPTION_INVALID_DISPOSITION) return        "EXCEPTION_INVALID_DISPOSITION" ;
    if (code==EXCEPTION_NONCONTINUABLE_EXCEPTION) return   "EXCEPTION_NONCONTINUABLE_EXCEPTION" ;
    if (code==EXCEPTION_PRIV_INSTRUCTION) return           "EXCEPTION_PRIV_INSTRUCTION" ;
    if (code==EXCEPTION_SINGLE_STEP) return                "EXCEPTION_SINGLE_STEP" ;
    if (code==EXCEPTION_STACK_OVERFLOW) return             "EXCEPTION_STACK_OVERFLOW" ;
    return "UNKNOWN_CODE" ;
}

LONG _stdcall ExcFilter(EXCEPTION_POINTERS *pptrs)
{
    if (logdir.length()>0) {
        QDir dir(logdir) ;
        if (!dir.exists()) dir.mkpath(logdir) ;
    }
    QFile f(logdir+appname+"_exception_"+
            QDateTime::currentDateTime().toString("yyyy_MM_dd_hh_mm_ss")+".log")  ;    
    if (f.open(QIODevice::WriteOnly)) {
        f.write(logheader.toLocal8Bit()) ;
        f.write(QString("\n").toLocal8Bit()) ;
        f.write(startdtstr.toLocal8Bit()) ;
        f.write(QString("Exception handled %1: %2\n").arg(pptrs->ExceptionRecord->ExceptionCode).arg
                (exceptionNameByCode(pptrs->ExceptionRecord->ExceptionCode)).toLocal8Bit()) ;
        f.close() ;
    }

    /*
    FILE * f = fopen("exc".log","w") ;
    fprintf(f,"Exception handled %lu: %s\n",pptrs->ExceptionRecord->ExceptionCode,
            exceptionNameByCode(pptrs->ExceptionRecord->ExceptionCode)) ;
    fclose(f) ;
    */
    return EXCEPTION_EXECUTE_HANDLER;
}

void setGlobalCatch(const QString & Aappname, const QString & Alogdir, const QString & Alogheader)
{
    appname = Aappname ;
    logdir = Alogdir ;
    logheader = Alogheader ;
    startdtstr = "App started at "+QDateTime::currentDateTime().toString("yyyy_MM_dd_hh_mm_ss")+"\n"  ;
    if (logdir.length()!=0)
        if (logdir.back()!=QDir::separator()) logdir+=QDir::separator() ;
    SetUnhandledExceptionFilter(ExcFilter);
}

