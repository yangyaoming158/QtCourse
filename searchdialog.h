#ifndef SEARCHDIALOG_H
#define SEARCHDIALOG_H

#include <QDialog>
#include <QPlainTextEdit>

namespace Ui {
class searchDialog;
}

class searchDialog : public QDialog
{
    Q_OBJECT

public:
    explicit searchDialog(QWidget *parent = nullptr, QPlainTextEdit *editor = nullptr);
    ~searchDialog();

private slots:
    void on_btnFindNext_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::searchDialog *ui;
    QPlainTextEdit *pEditor; // 【新增】用于保存编辑器的指针
};

#endif // SEARCHDIALOG_H
