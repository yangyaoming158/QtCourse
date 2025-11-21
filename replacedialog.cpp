#include "replacedialog.h"
#include "ui_replacedialog.h"
#include <QMessageBox>

replaceDialog::replaceDialog(QWidget *parent,QPlainTextEdit *editor)
    : QDialog(parent)
    , ui(new Ui::replaceDialog),
    pEditor(editor) // 【关键】初始化指针
{
    ui->setupUi(this);
    this->setWindowTitle("替换");
}

replaceDialog::~replaceDialog()
{
    delete ui;
}

void replaceDialog::on_btnFindNext_clicked()
{
    QString target = ui->lineEditSearch->text();
    if (target.isEmpty() || !pEditor) return;

    // 设置查找标志
    QTextDocument::FindFlags flags;
    if (ui->chkCase->isChecked()) flags |= QTextDocument::FindCaseSensitively;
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


void replaceDialog::on_btnReplace_clicked()
{
    QString target = ui->lineEditSearch->text();
    QString to = ui->lineEdit_2->text();

    if (target.isEmpty() || !pEditor) return;

    // 获取当前光标
    QTextCursor cursor = pEditor->textCursor();

    // 检查当前选中的文本是否正是我们要查找的文本
    // (这是为了防止用户光标乱点，导致替换了错误的内容)
    if (cursor.hasSelection() && cursor.selectedText() == target) {
        // 执行替换
        cursor.insertText(to);
        // 替换完后，自动找下一个
        on_btnFindNext_clicked();
    } else {
        // 如果当前没选中目标，就先找一个
        on_btnFindNext_clicked();
    }
}


void replaceDialog::on_btnRepalceAll_clicked()
{
    QString target = ui->lineEditSearch->text();
    QString to = ui->lineEdit_2->text();
    if (target.isEmpty() || !pEditor) return;

    // 1. 移动光标到文档开头 (或者根据需求从当前位置开始)
    pEditor->moveCursor(QTextCursor::Start);

    // 2. 循环查找并替换
    int count = 0;
    QTextDocument::FindFlags flags;
    if (ui->chkCase->isChecked()) flags |= QTextDocument::FindCaseSensitively;
    // 全部替换通常强制向下查找，忽略“向上”选项

    while (pEditor->find(target, flags)) {
        QTextCursor cursor = pEditor->textCursor();
        cursor.insertText(to);
        count++;
    }

    QMessageBox::information(this, "替换结束", QString("共替换了 %1 处。").arg(count));
}


void replaceDialog::on_btnCancel_clicked()
{
    this->close();
}

