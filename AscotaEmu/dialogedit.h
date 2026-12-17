#ifndef DIALOGEDIT_H
#define DIALOGEDIT_H

#include <QDialog>

namespace Ui {
class DialogEdit;
}

class DialogEdit : public QDialog
{
    Q_OBJECT

public:
    explicit DialogEdit(QWidget *parent = 0);
    ~DialogEdit();

    void setSrc(QString str) ;
    QString getSrc() ;    

private:
    Ui::DialogEdit *ui;
    QString initial_src ;
    bool confirmed_cancel = false ;

protected:
   //void closeEvent(QCloseEvent *e) override ;
    void reject() override ;

private slots:
    void doCancel() ;
};

#endif // DIALOGEDIT_H
