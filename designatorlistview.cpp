#include "designatorlistview.h"
#include "ui_designatorlistview.h"

KMDesignatorListView::KMDesignatorListView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::KMDesignatorListView)
{
    ui->setupUi(this);
    setupTableModel();
}

KMDesignatorListView::~KMDesignatorListView()
{
    delete ui;
}

void KMDesignatorListView::setupTableModel()
{
    dsgTableModel = new QSqlTableModel;
    dsgTableModel->setTable("aircraft_type_codes");
    dsgTableModel->setSort(6, Qt::SortOrder::AscendingOrder);
    dsgTableModel->select();

    dsgTableModel->setHeaderData(0, Qt::Horizontal, tr("ID"));
    dsgTableModel->setHeaderData(1, Qt::Horizontal, tr("ICAO Code"));
    dsgTableModel->setHeaderData(2, Qt::Horizontal, tr("Manufacturer"));
    dsgTableModel->setHeaderData(3, Qt::Horizontal, tr("Model"));
    dsgTableModel->setHeaderData(4, Qt::Horizontal, tr("Tags"));

    ui->designatorListView->setModel(dsgTableModel);
    ui->designatorListView->setModelColumn(6);
}
