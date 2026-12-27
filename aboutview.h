#ifndef ABOUTVIEW_H
#define ABOUTVIEW_H

#include <QWidget>

namespace Ui {
class KMAboutView;
}

class KMAboutView : public QWidget
{
    Q_OBJECT

public:
    explicit KMAboutView(QWidget *parent = nullptr);
    ~KMAboutView();

private:
    Ui::KMAboutView *ui;
};

#endif // ABOUTVIEW_H
