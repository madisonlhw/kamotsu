#ifndef TYPEDESIGNATORVIEW_H
#define TYPEDESIGNATORVIEW_H

#include <QMdiArea>
#include <QMdiSubWindow>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlField>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QStringList>
#include <QStringListModel>
#include <QTranslator>
#include <QWidget>

namespace Ui {
class KMTypeDesignatorView;
}

class KMTypeDesignatorView : public QWidget
{
    Q_OBJECT

public:
    explicit KMTypeDesignatorView(QWidget *parent = nullptr);
    ~KMTypeDesignatorView();

private slots:
    void onGoSearchPushButtonClicked();

    void onResetSearchPushButtonClicked();

    void onDeleteDesignatorPushButtonClicked();

    void onNewDesignatorPushButtonClicked();

private:
    Ui::KMTypeDesignatorView *ui;
    QSqlTableModel *tm;

    void setupSearchTypeModel();
    void setupTableModel();

    QMdiArea *getMdiParent();
};

#endif // TYPEDESIGNATORVIEW_H
