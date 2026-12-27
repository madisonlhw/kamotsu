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
            [this] {
                if (ui->designatorList->currentIndex().row() != -1) {
                    ui->editButton->setEnabled(true);
                    ui->deleteButton->setEnabled(true);
                }
            });

    QStringListModel *searchQueryModel = new QStringListModel();
    QStringList searchQueryModelTypes;
    searchQueryModelTypes << QCoreApplication::translate("ICAO Designator Search Query Types",
                                                         "ICAO Code")
                          << QCoreApplication::translate("ICAO Designator Search Query Types",
                                                         "Manufacturer")
                          << QCoreApplication::translate("ICAO Designator Search Query Types",
                                                         "Model");
    searchQueryModel->setStringList(searchQueryModelTypes);
    ui->queryTypeComboBox->setModel(searchQueryModel);
}

KMDesignatorWindow::~KMDesignatorWindow()
{
    delete ui;
}
