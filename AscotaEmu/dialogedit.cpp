#include "dialogedit.h"
#include "ui_dialogedit.h"
#include <QMessageBox>

DialogEdit::DialogEdit(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogEdit)
{
    ui->setupUi(this);

    connect(ui->buttonBox,SIGNAL(rejected()),this,SLOT(doCancel())) ;

    ui->plainTextEdit->setFocus() ;
}

DialogEdit::~DialogEdit()
{
    delete ui;
}

void DialogEdit::setSrc(QString str)
{
    initial_src = str ;

    ui->plainTextEdit->document()->setPlainText(str);
    // Перемещаем курсор в начало документа
    QTextCursor cursor = ui->plainTextEdit->textCursor();
    cursor.movePosition(QTextCursor::Start);
    ui->plainTextEdit->setTextCursor(cursor);

    // Прокручиваем, чтобы курсор оказался в верхней части
    ui->plainTextEdit->ensureCursorVisible();
}

QString DialogEdit::getSrc()
{
    return ui->plainTextEdit->document()->toPlainText() ;
}

void DialogEdit::reject()
{
    if ((getSrc()==initial_src)|| confirmed_cancel) {
        QDialog::reject() ;
        return ;
    }

    QMessageBox msgbox(QMessageBox::Question,
               "Подтверждение","Текст программы был изменен. Сохранить?",
                QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel,
                this);
    msgbox.setButtonText(QMessageBox::Yes, "Да");
    msgbox.setButtonText(QMessageBox::No, "Нет");
    msgbox.setButtonText(QMessageBox::Cancel, "Отмена");
    int r = msgbox.exec() ;
    if (r == QMessageBox::Yes) accept() ; else
    if (r == QMessageBox::No) QDialog::reject() ;
    // Вариант с отменой просто ничего не делаем
}

void DialogEdit::doCancel()
{
    confirmed_cancel = true ;
    reject() ;
}
