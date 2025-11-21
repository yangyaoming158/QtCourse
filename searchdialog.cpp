#include "searchdialog.h"
#include "ui_searchdialog.h"
#include <QMessageBox>

searchDialog::searchDialog(QWidget *parent,QPlainTextEdit *editor)
    : QDialog(parent)
    , ui(new Ui::searchDialog),
    pEditor(editor) // 【关键】初始化指针
{
    ui->setupUi(this);
}

searchDialog::~searchDialog()
{
    delete ui;
}
void searchDialog::on_btnFindNext_clicked()
{
    QString target = ui->lineEditSearch->text();
    if (target.isEmpty() || !pEditor) return;

    // 设置查找标志
    QTextDocument::FindFlags flags;
    if (ui->chkCaseSensitive->isChecked()) flags |= QTextDocument::FindCaseSensitively;
    if (ui->radioUp->isChecked()) flags |= QTextDocument::FindBackward;

    // --- 【修改开始】 ---

    // 1. 第一次尝试查找
    bool isFound = pEditor->find(target, flags);

    // 2. 如果没找到，尝试“循环查找”
    if (!isFound) {
        // 保存当前光标位置，万一真的全文都没有，好把光标放回来
        QTextCursor oldCursor = pEditor->textCursor();

        // 根据查找方向移动光标
        if (flags & QTextDocument::FindBackward) {
            // 如果是向上找，没找到，就跳到文档末尾再试一次
            pEditor->moveCursor(QTextCursor::End);
        } else {
            // 如果是向下找，没找到，就跳到文档开头再试一次
            pEditor->moveCursor(QTextCursor::Start);
        }

        // 3. 第二次尝试查找
        isFound = pEditor->find(target, flags);

        // 4. 如果还是没找到，那说明真的没有
        if (!isFound) {
            // 恢复光标位置，避免用户迷路
            pEditor->setTextCursor(oldCursor);
            QMessageBox::information(this, "查找", QString("找不到 \"%1\"").arg(target));
        }
    }
}


void searchDialog::on_pushButton_2_clicked()
{
    this->close();
}

