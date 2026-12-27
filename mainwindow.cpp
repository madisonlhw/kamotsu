#include "mainwindow.h"
#include "aboutview.h"
#include "designatorview.h"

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

    addEditMenu();
    addDataMenu();
    addToolsMenu();
    addHelpMenu();
}

void KMMainWindow::addEditMenu()
{
    QMenu *editMenu = this->menuBar()->addMenu(
        QCoreApplication::translate("Kamotsu Menus", "&Edit"));

    QAction *undoAction = editMenu->addAction(QCoreApplication::translate("Kamotsu Menus", "&Undo"));
    undoAction->setShortcut(QKeySequence::Undo);
    connect(undoAction, &QAction::triggered, this, &KMMainWindow::undo);

    QAction *redoAction = editMenu->addAction(QCoreApplication::translate("Kamotsu Menus", "&Redo"));
    redoAction->setShortcut(QKeySequence::Redo);
    connect(redoAction, &QAction::triggered, this, &KMMainWindow::redo);

    editMenu->addSeparator();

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

    editMenu->addSeparator();

    QAction *settingsAction = editMenu->addAction(
        QCoreApplication::translate("Kamotsu Menus", "&Settings"));
    settingsAction->setShortcut(QKeySequence::Preferences);
}

void KMMainWindow::addDataMenu()
{
    QMenu *dataMenu = this->menuBar()->addMenu(
        QCoreApplication::translate("Kamotsu Menus", "&Data"));

    QAction *icaoCodesAction = dataMenu->addAction(
        QCoreApplication::translate("Kamotsu Menus", "&ICAO Designators"));
    connect(icaoCodesAction, &QAction::triggered, this, &KMMainWindow::openIcaoDesignatorWindow);
}

void KMMainWindow::addToolsMenu()
{
    QMenu *toolsMenu = this->menuBar()->addMenu(
        QCoreApplication::translate("Kamotsu Menus", "&Tools"));

    QAction *icaoDocsAction = toolsMenu->addAction(
        QCoreApplication::translate("Kamotsu Menus", "&ICAO 8643"));
    connect(icaoDocsAction, &QAction::triggered, this, [this] {
        QDesktopServices::openUrl(QUrl(
            "https://www.icao.int/operational-safety/doc-8643-aircraft-type-designators/search"));
    });
}

void KMMainWindow::addHelpMenu()
{
    QMenu *helpMenu = this->menuBar()->addMenu(
        QCoreApplication::translate("Kamotsu Menus", "&Help"));

    QAction *aboutAction = helpMenu->addAction(
        QCoreApplication::translate("Kamotsu Menus", "&About"));
    connect(aboutAction, &QAction::triggered, this, [this] {
        KMAboutView *av = new KMAboutView(this);
        QMdiSubWindow *avSubWindow = mdiArea->addSubWindow(av);
        avSubWindow->setAttribute(Qt::WA_DeleteOnClose);
        avSubWindow->setMaximumHeight(300);
        avSubWindow->setMaximumWidth(600);
        av->show();
    });
}

void KMMainWindow::openIcaoDesignatorWindow()
{
    KMDesignatorView *dv = new KMDesignatorView(this);
    QMdiSubWindow *dvSubWindow = mdiArea->addSubWindow(dv);
    dvSubWindow->setAttribute(Qt::WA_DeleteOnClose);
    dvSubWindow->setMinimumHeight(600);
    dvSubWindow->setMinimumWidth(1024);
    dv->show();
}

void KMMainWindow::undo()
{
    if (QWidget *w = QApplication::focusWidget()) {
        QMetaObject::invokeMethod(w, "undo");
    }
}

void KMMainWindow::redo()
{
    if (QWidget *w = QApplication::focusWidget()) {
        QMetaObject::invokeMethod(w, "redo");
    }
}

void KMMainWindow::cut()
{
    if (QWidget *w = QApplication::focusWidget()) {
        QMetaObject::invokeMethod(w, "cut");
    }
}

void KMMainWindow::copy()
{
    if (QWidget *w = QApplication::focusWidget()) {
        QMetaObject::invokeMethod(w, "copy");
    }
}

void KMMainWindow::paste()
{
    if (QWidget *w = QApplication::focusWidget()) {
        QMetaObject::invokeMethod(w, "paste");
    }
}
