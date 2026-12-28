#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QApplication>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QKeySequence>
#include <QMainWindow>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QMenuBar>
#include <QMessageBox>
#include <QMetaObject>
#include <QTextEdit>
#include <QTranslator>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class KMMainWindow;
}
QT_END_NAMESPACE

class KMMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit KMMainWindow(QWidget *parent = nullptr);
    ~KMMainWindow() override;

private:
    Ui::KMMainWindow *ui;
    QMdiArea *mdiArea;

    void createMenu();

    void undo();
    void redo();
    void cut();
    void copy();
    void paste();

    void addEditMenu();
    void addDataMenu();
    void addToolsMenu();
    void addHelpMenu();

    void openIcaoDesignatorWindow();
};
#endif // MAINWINDOW_H
