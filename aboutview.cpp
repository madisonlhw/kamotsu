#include "aboutview.h"
#include "ui_aboutview.h"

KMAboutView::KMAboutView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::KMAboutView)
{
    ui->setupUi(this);
}

KMAboutView::~KMAboutView()
{
    delete ui;
}
