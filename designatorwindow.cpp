#include "designatorwindow.h"
#include "ui_designatorwindow.h"

KMDesignatorWindow::KMDesignatorWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::KMDesignatorWindow)
{
    ui->setupUi(this);
    setWindowTitle(QCoreApplication::translate("Kamotsu Window Titles", "ICAO Designators"));

    this->setMinimumHeight(600);
    this->setMinimumWidth(600);

    QStringListModel *testModel = new QStringListModel();
    QStringList testList;
    testList << "Boeing 747-400" << "Airbus A320";
    testModel->setStringList(testList);

    ui->designatorList->setModel(testModel);

    connect(ui->designatorList->selectionModel(),
            &QItemSelectionModel::selectionChanged,
            this,
            [this] { qDebug() << ui->designatorList->currentIndex().row(); });
}

KMDesignatorWindow::~KMDesignatorWindow()
{
    delete ui;
}
