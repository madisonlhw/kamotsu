#include "mainwindow.h"
#include "aboutview.h"

KMMainWindow::KMMainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QString(tr("Main Window")));
    this->showMaximized();

    mdiArea = new QMdiArea(this);
    mdiArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    mdiArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setCentralWidget(mdiArea);

    createMenu();
}

KMMainWindow::~KMMainWindow() {}

void KMMainWindow::createMenu()
{
    QMenu *fileMenu = this->menuBar()->addMenu(QString(tr("&File")));

    QAction *exitAction = fileMenu->addAction(QString(tr("E&xit")));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, [this] {
        QMessageBox exitBox(this);
        exitBox.setText(QString(tr("Are you sure you want to exit?")));
        exitBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        exitBox.setDefaultButton(QMessageBox::No);
        if (exitBox.exec() == QMessageBox::Yes) {
            exit(0);
        }
    });

    addEditMenu();
    addDataMenu();
    addToolsMenu();
    addHelpMenu();
}

void KMMainWindow::addEditMenu()
{
    QMenu *editMenu = this->menuBar()->addMenu(QString(tr("&Edit")));

    QAction *undoAction = editMenu->addAction(QString(tr("&Undo")));
    undoAction->setShortcut(QKeySequence::Undo);
    connect(undoAction, &QAction::triggered, this, &KMMainWindow::undo);

    QAction *redoAction = editMenu->addAction(QString(tr("&Redo")));
    redoAction->setShortcut(QKeySequence::Redo);
    connect(redoAction, &QAction::triggered, this, &KMMainWindow::redo);

    editMenu->addSeparator();

    QAction *cutAction = editMenu->addAction(QString(tr("Cu&t")));
    cutAction->setShortcut(QKeySequence::Cut);
    connect(cutAction, &QAction::triggered, this, &KMMainWindow::cut);

    QAction *copyAction = editMenu->addAction(QString(tr("&Copy")));
    copyAction->setShortcut(QKeySequence::Copy);
    connect(copyAction, &QAction::triggered, this, &KMMainWindow::copy);

    QAction *pasteAction = editMenu->addAction(QString(tr("&Paste")));
    pasteAction->setShortcut(QKeySequence::Paste);
    connect(pasteAction, &QAction::triggered, this, &KMMainWindow::paste);

    editMenu->addSeparator();

    QAction *settingsAction = editMenu->addAction(QString(tr("&Settings")));
    settingsAction->setShortcut(QKeySequence::Preferences);
}

void KMMainWindow::addDataMenu()
{
    QMenu *dataMenu = this->menuBar()->addMenu(QString(tr("&Data")));

    QAction *icaoCodesAction = dataMenu->addAction(tr("&ICAO Designators"));
    connect(icaoCodesAction, &QAction::triggered, this, &KMMainWindow::openIcaoDesignatorWindow);
}

void KMMainWindow::addToolsMenu()
{
    QMenu *toolsMenu = this->menuBar()->addMenu(QString(tr("&Tools")));

    QAction *icaoDocsAction = toolsMenu->addAction(tr("&ICAO 8643"));
    connect(icaoDocsAction, &QAction::triggered, this, [this] {
        QDesktopServices::openUrl(QUrl(
            "https://www.icao.int/operational-safety/doc-8643-aircraft-type-designators/search"));
    });
}

void KMMainWindow::addHelpMenu()
{
    QMenu *helpMenu = this->menuBar()->addMenu(QString(tr("&Help")));

    QAction *aboutAction = helpMenu->addAction(QString(tr("&About")));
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
    // KMTypeDesignatorView *dv = new KMTypeDesignatorView(this);
    // QMdiSubWindow *dvSubWindow = mdiArea->addSubWindow(dv);
    // dvSubWindow->setAttribute(Qt::WA_DeleteOnClose);
    // dvSubWindow->setMinimumHeight(800);
    // dvSubWindow->setMinimumWidth(1024);
    // dv->show();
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
