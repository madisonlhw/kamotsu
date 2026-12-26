#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QCoreApplication>
#include <QMainWindow>
#include <QMdiArea>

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
};
#endif // MAINWINDOW_H
