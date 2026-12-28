#include "typedesignatorview.h"
#include "ui_typedesignatorview.h"

KMTypeDesignatorView::KMTypeDesignatorView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::KMTypeDesignatorView)
{
    ui->setupUi(this);
    connect(ui->newDesignatorPushButton,
            &QPushButton::clicked,
            this,
            &KMTypeDesignatorView::onNewDesignatorPushButtonClicked);
    connect(ui->deleteDesignatorPushButton,
            &QPushButton::clicked,
            this,
            &KMTypeDesignatorView::onDeleteDesignatorPushButtonClicked);
    connect(ui->resetSearchPushButton,
            &QPushButton::clicked,
            this,
            &KMTypeDesignatorView::onResetSearchPushButtonClicked);
    connect(ui->goSearchPushButton,
            &QPushButton::clicked,
            this,
            &KMTypeDesignatorView::onGoSearchPushButtonClicked);
    setupSearchTypeModel();
    setupTableModel();
}

KMTypeDesignatorView::~KMTypeDesignatorView()
{
    delete ui;
}

void KMTypeDesignatorView::setupSearchTypeModel()
{
    QStringListModel *sqm = new QStringListModel();
    QStringList sqmTypes;

    sqmTypes << tr("ICAO Code") << tr("Manufacturer") << tr("Model");
    sqm->setStringList(sqmTypes);
    ui->searchTypeComboBox->setModel(sqm);
}

void KMTypeDesignatorView::setupTableModel()
{
    this->tm = new QSqlTableModel;
    tm->setTable("aircraft_type_codes");
    tm->setEditStrategy(QSqlTableModel::OnRowChange);
    tm->setSort(1, Qt::SortOrder::AscendingOrder);
    tm->select();

    tm->setHeaderData(0, Qt::Horizontal, tr("ID"));
    tm->setHeaderData(1, Qt::Horizontal, tr("ICAO Code"));
    tm->setHeaderData(2, Qt::Horizontal, tr("Manufacturer"));
    tm->setHeaderData(3, Qt::Horizontal, tr("Model"));
    tm->setHeaderData(4, Qt::Horizontal, tr("Tags"));

    ui->designatorTableView->setModel(tm);
    ui->designatorTableView->hideColumn(0);

    ui->designatorTableView->setColumnWidth(2, 150);
    ui->designatorTableView->setColumnWidth(3, 150);
    ui->designatorTableView->setColumnWidth(4, 550);

    ui->designatorTableView->sortByColumn(1, Qt::SortOrder::AscendingOrder);
}

QMdiArea *KMTypeDesignatorView::getMdiParent()
{
    QMdiSubWindow *sw = qobject_cast<QMdiSubWindow *>(this->parentWidget());
    return sw->mdiArea();
}

void KMTypeDesignatorView::onGoSearchPushButtonClicked()
{
    if (ui->searchQueryTextEdit->toPlainText().isEmpty()) {
    } else {
        switch (ui->searchTypeComboBox->currentIndex()) {
        case 0:
            tm->setFilter(
                QString("designator LIKE '%%1%'").arg(ui->searchQueryTextEdit->toPlainText()));
            break;
        case 1:
            tm->setFilter(
                QString("manufacturer LIKE '%%1%'").arg(ui->searchQueryTextEdit->toPlainText()));
            break;
        case 2:
            tm->setFilter(QString("model LIKE '%%1%'").arg(ui->searchQueryTextEdit->toPlainText()));
            break;
        default:
            tm->setFilter("");
            break;
        }
    }

    tm->select();
}

void KMTypeDesignatorView::onResetSearchPushButtonClicked()
{
    tm->setFilter("");
    tm->select();

    ui->searchQueryTextEdit->setPlainText("");
}

void KMTypeDesignatorView::onDeleteDesignatorPushButtonClicked()
{
    int selectedRow = ui->designatorTableView->currentIndex().row();

    if (selectedRow < 0) {
        QMessageBox noSelectionMessageBox(this);
        noSelectionMessageBox.setText(tr("No type designator was selected."));
        noSelectionMessageBox.exec();
    } else {
        QMessageBox confirmDeleteMessageBox(this);
        confirmDeleteMessageBox.setText(
            tr("Are you sure you want to delete this type designator?"));
        confirmDeleteMessageBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        confirmDeleteMessageBox.setDefaultButton(QMessageBox::No);

        if (confirmDeleteMessageBox.exec() == QMessageBox::Yes) {
            tm->removeRow(selectedRow);
            tm->select();
        }
    }
}

void KMTypeDesignatorView::onNewDesignatorPushButtonClicked()
{
    int newRow = tm->rowCount();
    tm->insertRow(newRow);
}
