#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QTextCursor>
#include <QFileDialog>
#include <QMessageBox>
#include <QFontDialog>
#include <QColorDialog>
#include <QPalette>
#include "aboutdialog.h"
#include "replacedialog.h"
#include "searchdialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_currentFilePath("") // 【新增】初始化为空
    ,m_isModified(false) // 【新增】初始化为 false (未修改)
{
    ui->setupUi(this);

    // --- 1. 创建并设置中央文本编辑区 ---
    m_editor = new CodeEditor(this);
    setCentralWidget(m_editor); // 将编辑区设置为主窗口的中央控件
    on_actionNew_triggered();



    // 2. 设置编辑器默认为“自动换行”模式
    m_editor->setLineWrapMode(QPlainTextEdit::WidgetWidth);

    // 确保菜单项是勾选的
    ui->actionTools->setChecked(true);
    ui->actionStatus->setChecked(true);

    // 确保控件本身是显示的
    ui->toolBar->setVisible(true);
    ui->statusbar->setVisible(true);

    // --- 2. 创建状态栏上的 QLabel 控件 ---
    m_statusLengthLabel = new QLabel("length: 0", this);
    m_statusLinesLabel = new QLabel("lines: 1", this);
    m_statusCursorLabel = new QLabel("Ln: 1, Col: 1", this);
    m_statusEncodingLabel = new QLabel("杨耀铭", this); // 自定义静态信息

    // 设置标签的最小宽度，防止内容变化时跳动
    m_statusLengthLabel->setMinimumWidth(100);
    m_statusLinesLabel->setMinimumWidth(80);
    m_statusCursorLabel->setMinimumWidth(120);

    // --- 3. 将 QLabel 添加到状态栏 (ui->statusBar) ---
    // addWidget 会将控件从左到右依次添加
    ui->statusbar->addWidget(m_statusLengthLabel);
    ui->statusbar->addWidget(m_statusLinesLabel);
    ui->statusbar->addWidget(m_statusCursorLabel);

    // addPermanentWidget 会将控件从右到左依次添加
    ui->statusbar->addPermanentWidget(m_statusEncodingLabel);

    // --- 4. 连接信号和槽 ---
    // 当编辑区的光标位置改变时，调用 updateStatusBar() 函数
    connect(m_editor, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::updateStatusBar);
    // 当编辑区的文本内容改变时，也调用 updateStatusBar() 函数
    connect(m_editor, &QPlainTextEdit::textChanged, this, &MainWindow::updateStatusBar);
    // 【新增】连接 textChanged 信号到我们的槽函数
    connect(m_editor, &QPlainTextEdit::textChanged, this, &MainWindow::on_document_modified);
    // --- 【在这里添加以下三行代码】---
    connect(m_editor, &QPlainTextEdit::copyAvailable, this, &MainWindow::on_textEdit_copyAvailable);
    connect(m_editor, &QPlainTextEdit::redoAvailable, this, &MainWindow::on_textEdit_redoAvailable);
    connect(m_editor, &QPlainTextEdit::undoAvailable, this, &MainWindow::on_textEdit_undoAvailable);

    // --- 5. 初始时调用一次，以显示默认值 ---
    updateStatusBar();

    ui->actionCopy->setEnabled(false);
    ui->actionCut->setEnabled(false);
    ui->actionRedo->setEnabled(false);
    ui->actionUndo->setEnabled(false);
    ui->actionWrap->setChecked(true);
}



MainWindow::~MainWindow()
{
    delete ui;
}

// 槽函数的具体实现
void MainWindow::updateStatusBar()
{
    // --- 1. 更新文本长度 ---
    int length = m_editor->toPlainText().length();
    m_statusLengthLabel->setText(QString("length: %1").arg(length));

    // --- 2. 更新总行数 ---
    int lineCount = m_editor->document()->lineCount();
    m_statusLinesLabel->setText(QString("lines: %1").arg(lineCount));

    // --- 3. 更新光标位置 ---
    // 获取当前光标
    QTextCursor cursor = m_editor->textCursor();
    // 获取行号 (blockNumber 从0开始，所以+1)
    int lineNumber = cursor.blockNumber() + 1;
    // 获取列号 (columnNumber 从0开始，所以+1)
    int columnNumber = cursor.columnNumber() + 1;

    m_statusCursorLabel->setText(QString("Ln: %1, Col: %2").arg(lineNumber).arg(columnNumber));
}

void MainWindow::on_actionAbout_triggered()
{
    aboutDialog dlg;
    dlg.exec();
}


void MainWindow::on_actionFind_triggered()
{
    searchDialog dlg(this,m_editor);
    dlg.exec();
}


void MainWindow::on_actionReplace_triggered()
{
    replaceDialog dlg(this, m_editor);
    dlg.exec();
}


void MainWindow::on_actionNew_triggered()
{
    if (maybeSave()) { // <-- 先检查
        m_editor->clear();
        m_currentFilePath = "";
        m_isModified = false; // <-- 重置状态
        updateWindowTitle();
    }
}


void MainWindow::on_actionOpen_triggered()
{
    if (maybeSave()) {
        QString filename = QFileDialog::getOpenFileName(this,"打开文件",".",tr("Text files (*.txt) ;; All (*.*)"));
        QFile file(filename);
        if(!file.open(QFile::ReadOnly | QFile::Text)){
            QMessageBox::warning(this,". .","打开文件失败");
            return;
        }
        QTextStream in(&file);
        QString text = in.readAll();
        m_editor->insertPlainText(text);
        m_isModified = false; // <-- 重置状态
        file.close();
        m_currentFilePath = filename;
        updateWindowTitle();
    }

}


void MainWindow::on_actionSave_triggered()
{
    // 1. 检查当前文件路径是否为空
    if (m_currentFilePath.isEmpty()) {
        // 如果为空，说明是新文件，行为和“另存为”完全一样
        // 直接调用“另存为”的槽函数，避免重复代码
        on_actionSaveAs_triggered();
    } else {
        // 如果路径不为空，直接覆盖保存到现有文件
        QFile file(m_currentFilePath);
        if (!file.open(QFile::WriteOnly | QFile::Text)) {
            QMessageBox::warning(this, "错误", "无法保存文件: " + file.errorString());
            return;
        }

        QTextStream out(&file);
        QString text = m_editor->toPlainText();
        out << text;
        file.close();

        // (可选) 可以在状态栏提示保存成功
        ui->statusbar->showMessage("文件已保存", 2000); // 显示2秒
        m_isModified = false; // <-- 保存成功，重置状态
        updateWindowTitle();
    }
}


void MainWindow::on_actionSaveAs_triggered()
{
    // 1. 弹出文件对话框，让用户选择保存路径
    // QFileDialog::getSaveFileName 会返回一个包含完整路径的 QString
    QString filePath = QFileDialog::getSaveFileName(this, "另存为", ".", "Text files (*.txt);;All files (*.*)");

    // 2. 检查用户是否点击了“取消”
    // 如果用户取消，返回的路径就是空字符串
    if (filePath.isEmpty()) {
        return;
    }

    // 3. 创建 QFile 对象并尝试打开文件
    QFile file(filePath);
    // 使用 WriteOnly 模式（只写），Text 模式（自动处理换行符）
    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, "错误", "无法保存文件: " + file.errorString());
        return;
    }

    // 4. 将编辑器中的内容写入文件
    QTextStream out(&file);
    QString text = m_editor->toPlainText(); // 从编辑器控件获取文本
    out << text;
    file.close();

    // 5. 【关键】更新当前文件路径和窗口标题
    m_currentFilePath = filePath;
    m_isModified = false; // <-- 保存成功，重置状态
    updateWindowTitle();
}

// 当编辑器内容发生任何改变时，这个槽函数就会被调用
void MainWindow::on_document_modified()
{
    m_isModified = true; // 将修改标志设为 true
    updateWindowTitle(); // 更新窗口标题
}
// 一个统一更新窗口标题的函数
void MainWindow::updateWindowTitle()
{
    QString title;
    if (m_currentFilePath.isEmpty()) {
        title = "新建文件";
    } else {
        title = QFileInfo(m_currentFilePath).fileName();
    }

    if (m_isModified) {
        title.prepend("*"); // 【核心】如果被修改过，就在前面加上星号
    }

    this->setWindowTitle(title);
}
bool MainWindow::maybeSave()
{
    // 如果文件没有被修改，直接返回 true，表示可以继续
    if (!m_isModified) {
        return true;
    }

    // 文件被修改过，弹出对话框
    const QMessageBox::StandardButton ret = QMessageBox::warning(this, "警告",
                                                                 "文件已被修改，是否要保存？",
                                                                 QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    // Discard 对应 "No" 按钮，Save 对应 "Yes"

    switch (ret) {
    case QMessageBox::Save:
        // 如果用户选择“保存”，就调用保存函数

        on_actionSave_triggered();
        return true;
    case QMessageBox::Cancel:
        // 如果用户选择“取消”，返回 false，表示中断当前操作
        return false;
    case QMessageBox::Discard:
        // 如果用户选择“不保存”，直接返回 true，表示可以继续
        break;
    default:
        break;
    }
    return true;
}
void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept(); // 如果可以继续，就接受关闭事件，窗口关闭
    } else {
        event->ignore(); // 否则，就忽略关闭事件，窗口保持打开
    }
}

void MainWindow::on_actionCopy_triggered()
{
    m_editor->copy();
}


void MainWindow::on_actionPaste_triggered()
{
    m_editor->paste();
}


void MainWindow::on_actionCut_triggered()
{
    m_editor->cut();
}


void MainWindow::on_actionUndo_triggered()
{
    m_editor->undo();
}


void MainWindow::on_actionRedo_triggered()
{
    m_editor->redo();
}


void MainWindow::on_textEdit_copyAvailable(bool b)
{
    ui->actionCopy->setEnabled(b);
    ui->actionCut->setEnabled(b);
}


void MainWindow::on_textEdit_redoAvailable(bool b)
{
    ui->actionRedo->setEnabled(b);
}


void MainWindow::on_textEdit_undoAvailable(bool b)
{
    ui->actionUndo->setEnabled(b);
}


void MainWindow::on_actionAll_triggered()
{
    if (m_editor) {
        m_editor->selectAll();
    }
}


void MainWindow::on_actionFontColor_triggered()
{
    // 1. 获取当前的调色板和文字颜色
    QPalette pal = m_editor->palette();
    QColor currentColor = pal.color(QPalette::Text);

    // 2. 弹出颜色选择对话框
    // getColor(初始颜色, 父窗口, 标题)
    QColor newColor = QColorDialog::getColor(currentColor, this, "选择字体颜色");

    // 3. 检查用户是否选择了有效的颜色 (如果点击取消，颜色是无效的)
    if (newColor.isValid()) {
        // 设置调色板的 "Text" (文本) 颜色角色
        pal.setColor(QPalette::Text, newColor);

        // 将修改后的调色板应用回编辑器
        m_editor->setPalette(pal);
    }
}


void MainWindow::on_actionBackgroundColor_triggered()
{
    // 1. 获取当前的调色板和背景颜色
    QPalette pal = m_editor->palette();
    // QPalette::Base 通常指文本输入框的背景色
    QColor currentColor = pal.color(QPalette::Base);

    // 2. 弹出颜色选择对话框
    QColor newColor = QColorDialog::getColor(currentColor, this, "选择背景颜色");

    // 3. 如果颜色有效
    if (newColor.isValid()) {
        // 设置调色板的 "Base" (背景) 颜色角色
        pal.setColor(QPalette::Base, newColor);

        // 将修改后的调色板应用回编辑器
        m_editor->setPalette(pal);
    }
}


void MainWindow::on_actionFont_triggered()
{
    bool ok;
    // 1. 获取当前编辑器的字体作为默认选中项
    QFont currentFont = m_editor->font();

    // 2. 弹出字体选择对话框
    // getFont(是否点击了OK, 初始字体, 父窗口)
    QFont newFont = QFontDialog::getFont(&ok, currentFont, this, "选择字体");

    // 3. 如果用户点击了 OK
    if (ok) {
        // 将新字体应用到编辑器
        m_editor->setFont(newFont);
    }
}


void MainWindow::on_actionWrap_triggered()
{
    // 1. 获取当前动作的勾选状态
    // 注意：这里假设您的动作对象名为 actionWrap
    bool isChecked = ui->actionWrap->isChecked();

    // 2. 根据状态设置编辑器的换行模式
    if (isChecked) {
        // 开启自动换行：模式设为 WidgetWidth (以控件宽度为界)
        m_editor->setLineWrapMode(QPlainTextEdit::WidgetWidth);
    } else {
        // 关闭自动换行：模式设为 NoWrap (不换行，会出现水平滚动条)
        m_editor->setLineWrapMode(QPlainTextEdit::NoWrap);
    }
}


void MainWindow::on_actionTools_triggered()
{
    // 1. 获取菜单项的勾选状态
    bool visible = ui->actionTools->isChecked();

    // 2. 设置工具栏的可见性
    // 注意：请检查您的工具栏 objectName，Qt默认通常是 toolBar 或 mainToolBar
    ui->toolBar->setVisible(visible);
}


void MainWindow::on_actionStatus_triggered()
{
    // 1. 获取菜单项的勾选状态
    bool visible = ui->actionStatus->isChecked();

    // 2. 设置状态栏的可见性
    // 注意：Qt默认的状态栏 objectName 通常是 statusbar (全小写或驼峰，请在ui文件确认)
    ui->statusbar->setVisible(visible);
}

