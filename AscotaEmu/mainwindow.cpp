#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "dialogedit.h"
#include "helper.h"
#include <QDir>
#include <QMessageBox>
#include "AscotaPyBind.h"
#include "qcallbackpythonbutton.h"
#include <QTimer>
#include <QDateTime>
#include <QHeaderView>
#include <QMdiSubWindow>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QInputDialog>
#include <QScrollBar>
#include <QFileDialog>
#include <QClipboard>
#include "logger.h"
#include "version.h"
#include "registry.h"
#include "guihelper.h"

const QString LASTPROGFILE = "lastprog.txt" ;
const QString TRANSLATEFUNC = "translate" ;
const QString EXECUTEFUNC = "execute" ;
const QString STARTTRANSLATEFUNC = "start_translate" ;
const QString STARTEXECUTEFUNC = "start_execute" ;
const QString INITAPPFUNC = "init_app" ;
const QString ASCOTA_SCRIPT = "ascota" ;
const QString ASCOTA_FILE = ASCOTA_SCRIPT+".py" ;
const QString MODEL_EXPORT_TPL = "binary.tpl" ;

const char * MODNAME_ASCOTA="Ascota" ;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    modelpointer(&model),
    modelexport(MODEL_EXPORT_TPL)
{
    ui->setupUi(this);
    qApp->setStyleSheet(Helper::readAllText("style.css",""));

    this->setCentralWidget(&mdiarea);

    textOut = new QPlainTextEdit();
    textOut->setReadOnly(true);
    label_term = new QLabel();
    label_term->setAlignment(Qt::AlignCenter) ;

    scroll_term = new QScrollArea();
    scroll_term->setBackgroundRole(QPalette::Dark);
    scroll_term->setWidget(label_term);
    scroll_term->show();
    scroll_term->setWidgetResizable(true);

    listSrc = new QListWidget() ;
    tableBinary = new QTableWidget() ;
    tableBinary->setEditTriggers(QAbstractItemView::NoEditTriggers) ;
    tableBinary->setShowGrid(false) ;
    tableBinary->setGridStyle(Qt::SolidLine) ;
    tableBinary->horizontalHeader()->setVisible(false);
    tableBinary->verticalHeader()->setVisible(false);
    widgetControls = new QWidget() ;
    labinfo = new QLabel() ;
    ui->statusBar->addPermanentWidget(labinfo) ;

    actionEdit = new QAction(QPixmap(0,0), "Edit program", this);
    connect(actionEdit, SIGNAL(triggered()), this, SLOT(ButEdit_clicked()));

    actionTranslate = new QAction(QPixmap(0,0), "Translate", this);
    connect(actionTranslate, SIGNAL(triggered()), this, SLOT(ButTranslate_clicked()));

    actionExec = new QAction(QPixmap(0,0), "Execute", this);
    connect(actionExec, SIGNAL(triggered()), this, SLOT(ButExec_clicked()));

    actionExecFromPos = new QAction(QPixmap(0,0), "Execute from line", this);
    connect(actionExecFromPos, SIGNAL(triggered()), this, SLOT(ButExecFromPos_clicked()));

    actionStop = new QAction(QPixmap(0,0), "Stop", this);
    connect(actionStop, SIGNAL(triggered()), this, SLOT(ButStop_clicked()));

    actionClearMsg = new QAction(QPixmap(0,0), "Clear messages", this);
    connect(actionClearMsg, SIGNAL(triggered()), this, SLOT(ButClearMsg_clicked()));

    actionClearTerm = new QAction(QPixmap(0,0), "Clear terminal", this);
    connect(actionClearTerm, SIGNAL(triggered()), this, SLOT(ButClearTerm_clicked()));

    actionReloadModule = new QAction(QPixmap(0,0), "Reload ascota.py", this);
    connect(actionReloadModule, SIGNAL(triggered()), this, SLOT(ButReloadModule_clicked()));

    actionSetDefaultPos = new QAction(QPixmap(0,0), "Set default windows cascade", this);
    connect(actionSetDefaultPos, SIGNAL(triggered()), this, SLOT(setDefaultWindowsPos()));

    actionInitApp = new QAction(QPixmap(0,0), "Call init_app()", this);
    connect(actionInitApp, SIGNAL(triggered()), this, SLOT(runInitApp()));

    actionSaveTermToClip = new QAction(QPixmap(0,0), "Save terminal to clipboard", this);
    connect(actionSaveTermToClip, SIGNAL(triggered()), this, SLOT(saveTermToClip()));

    actionSaveTermToFile = new QAction(QPixmap(0,0), "Save terminal to file", this);
    connect(actionSaveTermToFile, SIGNAL(triggered()), this, SLOT(saveTermToFile()));

    actionSaveBinaryToClip = new QAction(QPixmap(0,0), "Save binary to clipboard", this);
    connect(actionSaveBinaryToClip, SIGNAL(triggered()), this, SLOT(saveBinaryToClip()));

    actionSaveBinaryToFile = new QAction(QPixmap(0,0), "Save binary to file", this);
    connect(actionSaveBinaryToFile, SIGNAL(triggered()), this, SLOT(saveBinaryToFile()));

    actionAbout = new QAction(QPixmap(0,0), "Help", this);
    connect(actionAbout,SIGNAL(triggered()),this,SLOT(aboutClick())) ;

    connect(getRegistry(), SIGNAL(startExecute(const QString &, int)), this, SLOT(doStartExecute(const QString &, int)));

    ascotamenu = ui->menuBar->addMenu("Actions");
    miscmenu = ui->menuBar->addMenu("Misc");
    aboutmenu = ui->menuBar->addMenu("About");

    ascotamenu->addAction(actionEdit) ;
    ascotamenu->addAction(actionTranslate) ;
    ascotamenu->addAction(actionExec) ;
    ascotamenu->addAction(actionExecFromPos) ;
    ascotamenu->addAction(actionStop) ;
    ascotamenu->addAction(actionClearMsg) ;
    ascotamenu->addAction(actionClearTerm) ;
    ascotamenu->addAction(actionReloadModule) ;
    miscmenu->addAction(actionSetDefaultPos) ;
    miscmenu->addAction(actionInitApp) ;
    miscmenu->addAction(actionSaveTermToFile) ;
    miscmenu->addAction(actionSaveTermToClip) ;
    miscmenu->addAction(actionSaveBinaryToFile) ;
    miscmenu->addAction(actionSaveBinaryToClip) ;
    aboutmenu->addAction(actionAbout) ;

    addSubWindow(widgetControls,"Controls") ;
    addSubWindow(listSrc,"Program") ;
    addSubWindow(tableBinary,"Binary") ;
    addSubWindow(textOut,"Messages") ;
    addSubWindow(scroll_term,"Terminal") ;

    if (QFile::exists("position.json")) {
        QJsonDocument doc = QJsonDocument::fromJson(Helper::readAllBytes("position.json")) ;
        if (doc.object()["ismax"].toBool())
            this->setWindowState(Qt::WindowMaximized) ;
        else
            GUIHelper::setJsonObjectToWidgetGeom(doc.object(),this) ;
    }

    if (QFile::exists("windows.json")) {
        QJsonDocument doc = QJsonDocument::fromJson(Helper::readAllBytes("windows.json")) ;
        for (int i=0; i<doc.array().size(); i++)
            GUIHelper::setJsonObjectToWidgetGeom(doc.array()[i].toObject(),windows[i]) ;
    }
    else
        setDefaultWindowsPos() ;

    if (QFile::exists("hotkeys.json")) {
        QJsonDocument doc = QJsonDocument::fromJson(Helper::readAllBytes("hotkeys.json")) ;
        for (int i=0; i<doc.array().size(); i++) {
            QJsonObject row = doc.array()[i].toObject() ;
            if (row["action"].toString()=="Edit") actionEdit->setShortcut(row["key"].toString()) ;
            if (row["action"].toString()=="Translate") actionTranslate->setShortcut(row["key"].toString()) ;
            if (row["action"].toString()=="Execute") actionExec->setShortcut(row["key"].toString()) ;
            if (row["action"].toString()=="ExecuteFrom") actionExecFromPos->setShortcut(row["key"].toString()) ;
            if (row["action"].toString()=="Stop") actionStop->setShortcut(row["key"].toString()) ;
            if (row["action"].toString()=="ClearMsg") actionClearMsg->setShortcut(row["key"].toString()) ;
            if (row["action"].toString()=="ClearTerm") actionClearTerm->setShortcut(row["key"].toString()) ;
            if (row["action"].toString()=="ReloadModule") actionReloadModule->setShortcut(row["key"].toString()) ;
            if (row["action"].toString()=="InitApp") actionInitApp->setShortcut(row["key"].toString()) ;
        }
    }

    // Программа загружается раньше всего, чтобы даже при сбое загрузки, была в интерфейсе
    if (QFile::exists(LASTPROGFILE))
    {
        model.setFromText(Helper::readAllText(LASTPROGFILE,"")) ;
        Model2UI() ;
    }

    if (!QFile::exists(ASCOTA_FILE))
        if (QFile::exists("default.tmp"))
            Helper::writeAllText(ASCOTA_FILE,Helper::readAllText("default.tmp")) ;

    executor.addCcModule(MODNAME_ASCOTA,Init_AscotaModule) ;
    executor.initPython() ;

    getRegistry()->registerControlWidget(widgetControls) ;
    getRegistry()->registerTerminal(&terminal) ;
    getRegistry()->registerModel(&model) ;
    getRegistry()->registerModelPointer(&modelpointer) ;
    getRegistry()->registerModelDelay(&modeldelay) ;
    getRegistry()->registerExecutor(&executor) ;

    actionStop->setEnabled(false) ;

    QObject::connect(&terminal,SIGNAL(data_updated()),this,SLOT(terminal_refresh())) ;
    QObject::connect(&terminal,SIGNAL(on_print_outborder()),this,SLOT(notify_print_outborder())) ;
    QObject::connect(listSrc,SIGNAL(currentRowChanged(int)),this,SLOT(listSrc_currentRowChanged(int))) ;
    QObject::connect(tableBinary,SIGNAL(currentCellChanged(int,int,int,int)),this,SLOT(tableBinary_currentCellChanged(int,int,int,int))) ;
    QObject::connect(listSrc,SIGNAL(itemSelectionChanged()),this,SLOT(listSrc_itemSelectionChanged())) ;
    QObject::connect(tableBinary,SIGNAL(itemSelectionChanged()),this,SLOT(tableBinary_itemSelectionChanged())) ;
    QObject::connect(scroll_term->verticalScrollBar(),SIGNAL(rangeChanged(int,int)),this,SLOT(scroll_term_rangeChanged(int,int))) ;

    // Подключение к логгеру слота вывода текста у протокола
    QObject::connect(getLogger(),SIGNAL(receiveStr(const QString &)),this,SLOT(writeLogAndScrollToEnd(const QString &))) ;

    if (!executor.loadModule(ASCOTA_SCRIPT)) {
        QMessageBox::information(this,"Ошибка","Не удаётся загрузить модуль ascota.py") ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }

    terminal.clear() ;

    cellcolors[QPair(true,true)]=QColor::fromRgb(50,100,50) ;
    cellcolors[QPair(true,false)]=QColor::fromRgb(100,200,100) ;
    cellcolors[QPair(false,true)]=Qt::gray ;
    cellcolors[QPair(false,false)]=Qt::white ;

    resetReloadInfo() ;
    runInitApp() ;    
    if (model.getLinesCount()>0) ButTranslate_clicked() ;    
}

MainWindow::~MainWindow()
{
    delete textOut ;
    delete label_term ;
    delete scroll_term ;
    delete listSrc ;
    delete tableBinary ;
    delete widgetControls ;
    delete labinfo ;

    delete ascotamenu ;
    delete miscmenu ;
    delete aboutmenu ;

    delete actionEdit ;
    delete actionTranslate ;
    delete actionExec ;
    delete actionExecFromPos ;
    delete actionStop ;
    delete actionClearMsg ;
    delete actionClearTerm ;
    delete actionReloadModule ;
    delete actionSetDefaultPos ;
    delete actionInitApp ;
    delete actionSaveTermToClip ;
    delete actionSaveTermToFile ;
    delete actionSaveBinaryToClip ;
    delete actionSaveBinaryToFile ;
    delete actionAbout ;

    QJsonArray json ;
    for (QMdiSubWindow * window: windows)
        json.append(GUIHelper::WidgetGeomToJsonObject(window)) ;
    QJsonDocument doc ;
    doc.setArray(json) ;
    Helper::writeAllBytes("windows.json",doc.toJson()) ;

    QJsonObject obj = GUIHelper::WidgetGeomToJsonObject(this) ;
    obj["ismax"]=this->windowState()==Qt::WindowMaximized ;
    doc.setObject(obj) ;
    Helper::writeAllBytes("position.json",doc.toJson()) ;

    executor.unloadModule() ;
    delete ui;
}

void MainWindow::addSubWindow(QWidget *widget, const QString &title)
{
    QMdiSubWindow * window = mdiarea.addSubWindow(widget, Qt::WindowTitleHint) ;
    window->setWindowTitle(title) ;
    window->setWindowIcon(QIcon(QPixmap(1,1))) ;
    windows.append(window) ;
}

void MainWindow::handleFocusChange(QWidget *old, QWidget *now){
    QFileInfo newfi = QFileInfo(ASCOTA_FILE) ;
    actionReloadModule->setEnabled(newfi.lastModified()!=modulefi.lastModified()) ;
}

void MainWindow::ButEdit_clicked()
{
    DialogEdit d(this) ;    
    d.setSrc(model.getSrc());
    if (d.exec()==QDialog::Accepted)
    {
        model.setFromText(d.getSrc()) ;
        Helper::writeAllText(LASTPROGFILE,model.getSrc()) ;
        Model2UI() ;
        ButTranslate_clicked() ;
    }
}

void MainWindow::ButTranslate_clicked()
{
    if (!executor.execProcedureWithoutParams(STARTTRANSLATEFUNC)) {
        QMessageBox::information(this,"Ошибка","Не удаётся выполнить функцию "+STARTTRANSLATEFUNC) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }

    model.clearTranslated() ;
    for (int i=0; i<model.getLinesCount(); i++) {
        executor.clearParams() ;
        if (!executor.addParamInt(i)) {
            QMessageBox::information(this,"Ошибка","Не удаётся добавить аргумент номера строки: "+QString::number(i)) ;
            textOut->appendPlainText(executor.getLastPythonError()) ;
            break ;
        }
        if (!executor.addParamString(model.getLine(i))) {
            QMessageBox::information(this,"Ошибка","Не удаётся добавить аргумент строки: "+model.getLine(i)) ;
            textOut->appendPlainText(executor.getLastPythonError()) ;
            break ;
        }
        // Этот вызов нужен для запоминания в модели соответствия строк исходника и бинарных данных
        model.setCurrentSrcNum(i) ;
        if (!executor.execFunctionWithParams(TRANSLATEFUNC)) {
            QMessageBox::information(this,"Ошибка","Не удаётся выполнить функцию "+TRANSLATEFUNC+" с аргументами "+
                                       QString::number(i)+", "+model.getLine(i)) ;
            textOut->appendPlainText(executor.getLastPythonError()) ;
            break ;
        }
    }
    Model2UI() ;
}

void MainWindow::listSrc_currentRowChanged(int currentRow)
{
    tableBinary->clearSelection() ;
    updateColorsSrc() ;
    updateColorsBin() ;
}

void MainWindow::tableBinary_currentCellChanged(int currentRow, int currentColumn, int previousRow, int previousColumn)
{
    updateColorsSrc() ;
    updateColorsBin() ;
}

void MainWindow::doStartExecute(const QString & str, int startn) {
    if (model.getTranslatedCount()==0) {
        QMessageBox::information(this,"Ошибка","Нет команд для выполнения, выполните трансляцию") ;
        return ;
    }

    executor.clearParams() ;
    if (!executor.addParamString(str)) {
        QMessageBox::information(this,"Ошибка","Не удаётся добавить аргумент строки: "+str) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }
    if (!executor.execFunctionWithParams(STARTEXECUTEFUNC)) {
        QMessageBox::information(this,"Ошибка","Не удаётся выполнить функцию "+STARTEXECUTEFUNC) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }

    modelpointer.setIndexAndDirectionToStartN(startn) ;
    flag_stop = false ;
    execNext() ;
}

void MainWindow::runInitApp()
{
    if (!executor.execProcedureWithoutParams(INITAPPFUNC)) {
        QMessageBox::information(this,"Ошибка","Не удаётся выполнить функцию "+INITAPPFUNC) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }
}

void MainWindow::saveTermToFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save terminal",
                                                    "",
                                                    "PNG (*.png)");
    if (fileName!="") terminal.getData().save(fileName,"PNG") ;
}

void MainWindow::saveTermToClip()
{
    QGuiApplication::clipboard()->setPixmap(terminal.getData(), QClipboard::Clipboard) ;
    QMessageBox::information(this,"Сообщение","Терминал скопирован в буфер обмена") ;
}

void MainWindow::saveBinaryToFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save binary",
                                                    "",
                                                    "Plaintext (*.txt)");
    if (fileName!="") Helper::writeAllText(fileName,modelexport.getModelData(model)) ;
}

void MainWindow::saveBinaryToClip()
{
    QGuiApplication::clipboard()->setText(modelexport.getModelData(model)) ;
    QMessageBox::information(this,"Сообщение","Бинарный код скопирован в буфер обмена") ;
}

void MainWindow::notify_print_outborder()
{
    textOut->appendPlainText("Печать за границами терминала!") ;
}

void MainWindow::scroll_term_rangeChanged(int min, int max)
{
    scroll_term->verticalScrollBar()->setValue(max) ;
}

void MainWindow::ButExec_clicked()
{
    doStartExecute("",0) ;
}

void MainWindow::ButExecFromPos_clicked()
{
    bool ok;
    int startn = QInputDialog::getInt(this, "Execute",
                                     "Start line:", 0, 0, 10000, 1, &ok);
    if (ok) doStartExecute("",startn) ;
}

void MainWindow::ButClearMsg_clicked()
{
    textOut->clear();
}

void MainWindow::ButClearTerm_clicked()
{
    terminal.clear() ;
}

void MainWindow::ButStop_clicked()
{
    flag_stop = true ;
}

void MainWindow::ButReloadModule_clicked()
{
    qDeleteAll(widgetControls->children()) ;

    if (!executor.reloadModule(ASCOTA_SCRIPT)) {
        QMessageBox::information(this,"Ошибка","Не удаётся перезагрузить модуль ascota.py") ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }

    resetReloadInfo() ;
    runInitApp() ;
}

void MainWindow::listSrc_itemSelectionChanged()
{
    tableBinary->clearSelection() ;
    updateColorsSrc() ;
    updateColorsBin() ;
}

void MainWindow::tableBinary_itemSelectionChanged()
{
    updateColorsSrc() ;
    updateColorsBin() ;
}

void MainWindow::setDefaultWindowsPos()
{
    windows[0]->setGeometry(0,0,this->width(),this->height()/4) ;
    windows[1]->setGeometry(0,this->height()/4,this->width()/3,this->height()/4) ;
    windows[2]->setGeometry(this->width()/3,this->height()/4,2*this->width()/3,this->height()/4) ;
    windows[3]->setGeometry(0,2*this->height()/4,this->width(),this->height()/4-40) ;
    windows[4]->setGeometry(0,3*this->height()/4-40,this->width(),this->height()/4-40) ;
}

void MainWindow::Model2UI()
{
    listSrc->clear();
    for (int i=0; i<model.getLinesCount(); i++)
        listSrc->addItem(model.getLine(i));
    tableBinary->clear();

    tableBinary->setColumnCount(model.getAllPosesCount()+model.CountFreeCols()) ;
    tableBinary->setRowCount(model.getTranslatedCount());
    for (int i=0; i<model.getTranslatedCount(); i++) {
        tableBinary->setItem(i,0,new QTableWidgetItem(model.getLineValue1(i))) ;
        tableBinary->setItem(i,1,new QTableWidgetItem(model.getLineValue2(i))) ;
        for (int j=0; j<model.getAllPosesCount(); j++)
            tableBinary->setItem(i,j+model.CountFreeCols(),new QTableWidgetItem(model.getTranslatedByPos(i,model.getPoseAt(j)))) ;
    }

    for (int i=0; i<model.getTranslatedCount(); i++)
        if (model.isBinaryRowTotalEmpty(i))
            tableBinary->hideRow(i) ;
        else // Обязательно надо явным образом показать ряд - clear() не очищает признак скрытого ряда
            tableBinary->showRow(i) ;

    tableBinary->resizeColumnsToContents() ;
    tableBinary->resizeRowsToContents() ;
}

void MainWindow::writeLogAndScrollToEnd(const QString &str)
{
    textOut->appendPlainText(str) ;
    textOut->verticalScrollBar()->setValue(textOut->verticalScrollBar()->maximum());
}

void MainWindow::aboutClick()
{
    QMessageBox::information(this,"About",
                             QString("Эмулятор программируемой механической вычислительной машины Аскота 170/55.\n")+
                             QString("Интерфейс и API на C++/Qt, логика ассемблирования и выполнения на Python.\n")+
                             QString("Версия %1-%3").arg(TAG).arg(COMMIT)) ;
}

void MainWindow::resetReloadInfo()
{
    modulefi = QFileInfo(ASCOTA_FILE) ;
    actionReloadModule->setEnabled(false) ;
}

void MainWindow::updateColorsSrc()
{
    QList<QPoint> bincells ;
    for (auto item: tableBinary->selectedItems())
        if (item->isSelected()) bincells.append(QPoint(item->column(),item->row())) ;
    QList<int> list = model.getSrcRowsByBinCells(bincells) ;

    for (int i=0; i<listSrc->count(); i++)
        listSrc->item(i)->setBackgroundColor(
            cellcolors[QPair(list.contains(i),listSrc->currentRow()==i)]);
}

void MainWindow::updateColorsBin()
{
    QList<QPoint> bincells = model.getBinCellsBySrcRow(listSrc->currentRow()) ;

    for (int i=0; i<tableBinary->columnCount(); i++)
        for (int j=0; j<tableBinary->rowCount(); j++)
            tableBinary->item(j,i)->setBackgroundColor(
                 cellcolors[QPair(bincells.contains(QPoint(i,j)),tableBinary->item(j,i)->isSelected())]) ;
}

void MainWindow::terminal_refresh()
{
    label_term->setPixmap(terminal.getData()) ;
}

void MainWindow::execNext()
{
    actionExec->setEnabled(true) ;
    actionStop->setEnabled(false) ;
    labinfo->clear() ;
    if (flag_stop) return ;

    tableBinary->clearSelection() ;
    for (int i=0; i<tableBinary->columnCount(); i++)
      tableBinary->item(modelpointer.getCurrentIndex(),i)->setSelected(true) ;

    executor.clearParams() ;
    QList<QString> sourceline = model.getTranslatedSrc(modelpointer.getCurrentIndex()) ;
    if (!executor.addParamInt(modelpointer.getCurrentIndex())) {
        QMessageBox::information(this,"Ошибка","Не удаётся добавить аргумент 0 "+QString::number(modelpointer.getCurrentIndex())) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }
    if (!executor.addParamString(model.getLineValue1(modelpointer.getCurrentIndex()))) {
        QMessageBox::information(this,"Ошибка","Не удаётся добавить аргумент 1 "+model.getLineValue1(modelpointer.getCurrentIndex())) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }
    if (!executor.addParamString(model.getLineValue2(modelpointer.getCurrentIndex()))) {
        QMessageBox::information(this,"Ошибка","Не удаётся добавить аргумент 2 "+model.getLineValue2(modelpointer.getCurrentIndex())) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }
    if (!executor.addParamStringList(sourceline)) {
        QMessageBox::information(this,"Ошибка","Не удаётся добавить аргумент "+sourceline.join("   ")) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }
    if (!executor.execFunctionWithParams(EXECUTEFUNC)) {
        QMessageBox::information(this,"Ошибка","Не удаётся выполнить функцию "+EXECUTEFUNC+" с аргументом "+sourceline.join("   ")) ;
        textOut->appendPlainText(executor.getLastPythonError()) ;
        return ;
    }

    if (executor.getFuncResultAsBool()) return ;

    modelpointer.updateCurrentIndex() ;

    QTimer::singleShot(modeldelay.getCurrentDelayAndReset(),this,SLOT(execNext())) ;
    actionExec->setEnabled(false) ;
    actionStop->setEnabled(true) ;
    labinfo->setText("Execute in progress...") ;
}
