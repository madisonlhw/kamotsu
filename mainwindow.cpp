#include "mainwindow.h"
#include "ui_mainwindow.h"

KMMainWindow::KMMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::KMMainWindow)
{
    ui->setupUi(this);
}

KMMainWindow::~KMMainWindow()
{
    delete ui;
}
