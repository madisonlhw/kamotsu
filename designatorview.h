#ifndef DESIGNATORVIEW_H
#define DESIGNATORVIEW_H

#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlField>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QStringList>
#include <QStringListModel>
#include <QWidget>

namespace Ui {
class KMDesignatorView;
}

class KMDesignatorView : public QWidget
{
    Q_OBJECT

public:
    explicit KMDesignatorView(QWidget *parent = nullptr);
    ~KMDesignatorView();

private slots:
    void onQueryGoPushButtonClicked();

    void onQueryResetPushButtonClicked();

    void onNewPushButtonClicked();

    void onDeletePushButtonClicked();

private:
    Ui::KMDesignatorView *ui;

    QSqlTableModel *tm;
};

#endif // DESIGNATORVIEW_H
