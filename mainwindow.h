#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QCoreApplication>
#include <QKeySequence>
#include <QMainWindow>
#include <QMdiArea>
#include <QMenuBar>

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
};
#endif // MAINWINDOW_H
