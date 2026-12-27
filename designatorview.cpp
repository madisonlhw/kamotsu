#include "designatorview.h"
#include "ui_designatorview.h"

#include <QDebug>

KMDesignatorView::KMDesignatorView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::KMDesignatorView)
{
    ui->setupUi(this);
    connect(ui->deletePushButton,
            &QPushButton::clicked,
            this,
            &KMDesignatorView::onDeletePushButtonClicked);
    connect(ui->newPushButton,
            &QPushButton::clicked,
            this,
            &KMDesignatorView::onNewPushButtonClicked);
    connect(ui->queryResetPushButton,
            &QPushButton::clicked,
            this,
            &KMDesignatorView::onQueryResetPushButtonClicked);
    connect(ui->queryGoPushButton,
            &QPushButton::clicked,
            this,
            &KMDesignatorView::onQueryGoPushButtonClicked);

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

    this->tm = new QSqlTableModel;
    tm->setTable("aircraft_type_codes");
    tm->setEditStrategy(QSqlTableModel::OnRowChange);
    tm->select();

    tm->setHeaderData(0, Qt::Horizontal, QCoreApplication::translate("Designator View Table", "ID"));
    tm->setHeaderData(1,
                      Qt::Horizontal,
                      QCoreApplication::translate("ICAO Designator Search Query Types",
                                                  "ICAO Code"));
    tm->setHeaderData(2,
                      Qt::Horizontal,
                      QCoreApplication::translate("ICAO Designator Search Query Types",
                                                  "Manufacturer"));
    tm->setHeaderData(3,
                      Qt::Horizontal,
                      QCoreApplication::translate("ICAO Designator Search Query Types", "Model"));

    ui->designatorTableView->setModel(tm);
    ui->designatorTableView->hideColumn(0);

    ui->designatorTableView->setColumnWidth(2, 150);
    ui->designatorTableView->setColumnWidth(3, 150);
    ui->designatorTableView->setColumnWidth(4, 550);

    ui->designatorTableView->sortByColumn(1, Qt::SortOrder::AscendingOrder);
}

KMDesignatorView::~KMDesignatorView()
{
    delete ui;
}

void KMDesignatorView::onQueryGoPushButtonClicked()
{
    if (ui->queryTextEdit->toPlainText().isEmpty()) {
    } else {
        switch (ui->queryTypeComboBox->currentIndex()) {
        case 0:
            tm->setFilter(QString("designator LIKE '%%1%'").arg(ui->queryTextEdit->toPlainText()));
            break;
        case 1:
            tm->setFilter(QString("manufacturer LIKE '%%1%'").arg(ui->queryTextEdit->toPlainText()));
            break;
        case 2:
            tm->setFilter(QString("model LIKE '%%1%'").arg(ui->queryTextEdit->toPlainText()));
            break;
        default:
            tm->setFilter("");
            break;
        }
    }

    tm->select();
}

void KMDesignatorView::onQueryResetPushButtonClicked()
{
    tm->setFilter("");
    tm->select();

    ui->queryTextEdit->setText("");
}

void KMDesignatorView::onNewPushButtonClicked()
{
    int newRow = tm->rowCount();
    tm->insertRow(newRow);
}

void KMDesignatorView::onDeletePushButtonClicked()
{
    int selectedRow = ui->designatorTableView->currentIndex().row();

    if (selectedRow < 0) {
        QMessageBox noSelectionMessageBox(this);
        noSelectionMessageBox.setText(
            QCoreApplication::translate("Type Designator Management",
                                        "No type designator was selected."));
        noSelectionMessageBox.exec();
    } else {
        QMessageBox confirmDeleteMessageBox(this);
        confirmDeleteMessageBox.setText(
            QCoreApplication::translate("Type Designator Management",
                                        "Are you sure you want to delete this type designator?"));
        confirmDeleteMessageBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        confirmDeleteMessageBox.setDefaultButton(QMessageBox::No);

        if (confirmDeleteMessageBox.exec() == QMessageBox::Yes) {
            tm->removeRow(selectedRow);
            tm->select();
        }
    }
}
