#ifndef DESIGNATORLISTVIEW_H
#define DESIGNATORLISTVIEW_H

#include <QSqlTableModel>
#include <QTranslator>
#include <QWidget>

namespace Ui {
class KMDesignatorListView;
}

class KMDesignatorListView : public QWidget
{
    Q_OBJECT

public:
    explicit KMDesignatorListView(QWidget *parent = nullptr);
    ~KMDesignatorListView();

private:
    Ui::KMDesignatorListView *ui;
    QSqlTableModel *dsgTableModel;

    void setupTableModel();

    int selectedId = -1;
};

#endif // DESIGNATORLISTVIEW_H
