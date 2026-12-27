#ifndef DESIGNATORWINDOW_H
#define DESIGNATORWINDOW_H

#include <QDebug>
#include <QDialog>
#include <QItemSelectionModel>
#include <QStringList>
#include <QStringListModel>

namespace Ui {
class KMDesignatorWindow;
}

class KMDesignatorWindow : public QDialog
{
    Q_OBJECT

public:
    explicit KMDesignatorWindow(QWidget *parent = nullptr);
    ~KMDesignatorWindow();

private slots:
    void onKMDesignatorWindowRejected();

private:
    Ui::KMDesignatorWindow *ui;

    QItemSelectionModel *designatorListModel;
};

#endif // DESIGNATORWINDOW_H
