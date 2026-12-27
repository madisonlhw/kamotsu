#include "designatorview.h"
#include "ui_designatorview.h"

KMDesignatorView::KMDesignatorView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::KMDesignatorView)
{
    ui->setupUi(this);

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

KMDesignatorView::~KMDesignatorView()
{
    delete ui;
}
