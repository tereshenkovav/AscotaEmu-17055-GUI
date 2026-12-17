#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "qpythonexecutor.h"
#include "model.h"
#include "modelpointer.h"
#include "modeldelay.h"
#include "ascotaterminal.h"
#include <QFileInfo>
#include <QMdiArea>
#include <QPlainTextEdit>
#include <QLabel>
#include <QListWidget>
#include <QTableWidget>
#include <QScrollArea>
#include "modelexport.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void ButEdit_clicked();

    void ButTranslate_clicked();

    void listSrc_currentRowChanged(int currentRow);

    void tableBinary_currentCellChanged(int currentRow, int currentColumn, int previousRow, int previousColumn);

    void ButExec_clicked();

    void ButExecFromPos_clicked();

    void ButClearMsg_clicked();

    void ButClearTerm_clicked();

    void ButStop_clicked();

    void ButReloadModule_clicked() ;

    void listSrc_itemSelectionChanged() ;
    void tableBinary_itemSelectionChanged() ;

    void setDefaultWindowsPos() ;

    void doStartExecute(const QString & str, int startn) ;

    void runInitApp() ;

    void saveTermToFile() ;

    void saveTermToClip() ;

    void saveBinaryToFile() ;

    void saveBinaryToClip() ;

    void notify_print_outborder() ;

    void scroll_term_rangeChanged(int min, int max) ;

    void Model2UI() ;

    void writeLogAndScrollToEnd(const QString & str) ;

    void aboutClick() ;

private:
    Ui::MainWindow *ui;
    QPythonExecutor executor ;
    Model model ;
    ModelPointer modelpointer ;
    ModelDelay modeldelay ;
    ModelExport modelexport ;
    AscotaTerminal terminal ;
    QFileInfo modulefi ;
    QMap<QPair<bool,bool>,QColor> cellcolors ;
    bool flag_stop = false ;
    void resetReloadInfo() ;
    void updateColorsSrc() ;
    void updateColorsBin() ;

    void addSubWindow(QWidget * widget, const QString & title) ;

    QMdiArea mdiarea ;
    QList<QMdiSubWindow*> windows ;

    QMenu * ascotamenu ;
    QMenu * miscmenu ;
    QMenu * aboutmenu ;
    QAction * actionEdit ;
    QAction * actionTranslate ;
    QAction * actionExec ;
    QAction * actionExecFromPos ;
    QAction * actionStop ;
    QAction * actionClearMsg ;
    QAction * actionClearTerm ;
    QAction * actionReloadModule ;
    QAction * actionSetDefaultPos ;
    QAction * actionInitApp ;
    QAction * actionSaveTermToClip ;
    QAction * actionSaveTermToFile ;
    QAction * actionSaveBinaryToClip ;
    QAction * actionSaveBinaryToFile ;
    QAction * actionAbout ;

    QPlainTextEdit * textOut ;
    QScrollArea * scroll_term ;
    QLabel * label_term ;
    QListWidget * listSrc ;
    QTableWidget * tableBinary ;
    QWidget * widgetControls ;
    QLabel * labinfo ;

public slots:
    void terminal_refresh() ;
    void execNext() ;
    void handleFocusChange(QWidget *old, QWidget *now) ;
};

#endif // MAINWINDOW_H
