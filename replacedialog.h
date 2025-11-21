#ifndef REPLACEDIALOG_H
#define REPLACEDIALOG_H

#include <QDialog>
#include <QPlainTextEdit>
namespace Ui {
class replaceDialog;
}

class replaceDialog : public QDialog
{
    Q_OBJECT

public:
    explicit replaceDialog(QWidget *parent = nullptr,QPlainTextEdit *editor = nullptr);
    ~replaceDialog();

private slots:
    void on_btnFindNext_clicked();

    void on_btnReplace_clicked();

    void on_btnRepalceAll_clicked();

    void on_btnCancel_clicked();

private:
    Ui::replaceDialog *ui;
    QPlainTextEdit *pEditor; // 【新增】用于保存编辑器的指针
};

#endif // REPLACEDIALOG_H
