#include "mainwindow.h"

KMMainWindow::KMMainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QCoreApplication::translate("Kamotsu", "Main Window"));

    mdiArea = new QMdiArea(this);
    mdiArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    mdiArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setCentralWidget(mdiArea);

    createMenu();
}

KMMainWindow::~KMMainWindow() {}

void KMMainWindow::createMenu()
{
    QMenu *fileMenu = this->menuBar()->addMenu(
        QCoreApplication::translate("Kamotsu Menus", "&File"));

    QAction *exitAction = fileMenu->addAction(QCoreApplication::translate("Kamotsu Menus", "E&xit"));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    QMenu *editMenu = this->menuBar()->addMenu(
        QCoreApplication::translate("Kamotsu Menus", "&Edit"));

    QAction *cutAction = editMenu->addAction(QCoreApplication::translate("Kamotsu Menus", "Cu&t"));
    cutAction->setShortcut(QKeySequence::Cut);
    connect(cutAction, &QAction::triggered, this, &KMMainWindow::cut);

    QAction *copyAction = editMenu->addAction(QCoreApplication::translate("Kamotsu Menus", "&Copy"));
    copyAction->setShortcut(QKeySequence::Copy);
    connect(copyAction, &QAction::triggered, this, &KMMainWindow::copy);

    QAction *pasteAction = editMenu->addAction(
        QCoreApplication::translate("Kamotsu Menus", "&Paste"));
    pasteAction->setShortcut(QKeySequence::Paste);
    connect(pasteAction, &QAction::triggered, this, &KMMainWindow::paste);
}

void KMMainWindow::cut()
{
    if (auto *editor = activeEditor()) {
        editor->cut();
    }
}

void KMMainWindow::copy()
{
    if (auto *editor = activeEditor()) {
        editor->copy();
    }
}

void KMMainWindow::paste()
{
    if (auto *editor = activeEditor()) {
        editor->paste();
    }
}

QTextEdit *KMMainWindow::activeEditor() const
{
    if (QMdiSubWindow *activeSubWindow = mdiArea->activeSubWindow()) {
        return qobject_cast<QTextEdit *>(activeSubWindow->widget());
    }
    return nullptr;
}
