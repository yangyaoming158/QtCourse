#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include "codeeditor.h"
#include <QCloseEvent> // <-- 包含头文件

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 自定义槽函数，用于更新状态栏信息
    void updateStatusBar();

    void on_actionAbout_triggered();

    void on_actionFind_triggered();

    void on_actionReplace_triggered();

    void on_actionNew_triggered();

    void on_actionOpen_triggered();

    void on_actionSave_triggered();

    void on_actionSaveAs_triggered();

    // 【新增】当编辑器内容被修改时调用的槽函数
    void on_document_modified();

    void on_actionCopy_triggered();

    void on_actionPaste_triggered();

    void on_actionCut_triggered();

    void on_actionUndo_triggered();

    void on_actionRedo_triggered();

    void on_textEdit_copyAvailable(bool b);

    void on_textEdit_redoAvailable(bool b);

    void on_textEdit_undoAvailable(bool b);

    void on_actionAll_triggered();

    void on_actionFontColor_triggered();

    void on_actionBackgroundColor_triggered();

    void on_actionFont_triggered();

    void on_actionWrap_triggered();

    void on_actionTools_triggered();

    void on_actionStatus_triggered();

protected:
    // 【新增】重写主窗口的关闭事件处理函数
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::MainWindow *ui;

    CodeEditor *m_editor;       // 文本编辑区
    // 【新增】一个布尔变量，用于跟踪文件是否被修改
    bool m_isModified;

    // --- 状态栏上的标签控件 ---
    QLabel *m_statusLengthLabel;    // 显示文本长度
    QLabel *m_statusLinesLabel;     // 显示总行数
    QLabel *m_statusCursorLabel;    // 显示光标位置 (行号和列号)
    QLabel *m_statusEncodingLabel;  // 显示自定义信息

    // 【新增】用于存储当前文件路径的成员变量
    QString m_currentFilePath;

    // 【新增】一个辅助函数，用于在关闭前检查是否需要保存
    bool maybeSave();

    // 【新增】一个函数，用于根据当前状态更新窗口标题
    void updateWindowTitle();
};
#endif // MAINWINDOW_H
