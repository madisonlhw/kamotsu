#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QCoreApplication>
#include <QKeySequence>
#include <QMainWindow>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QMenuBar>
#include <QTextEdit>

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

    QTextEdit *activeEditor() const;
    void addEditMenu();
    void addDataMenu();
};
#endif // MAINWINDOW_H
