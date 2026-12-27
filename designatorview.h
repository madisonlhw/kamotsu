#ifndef DESIGNATORVIEW_H
#define DESIGNATORVIEW_H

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

private:
    Ui::KMDesignatorView *ui;
};

#endif // DESIGNATORVIEW_H
