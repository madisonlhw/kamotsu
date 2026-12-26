#include "mainwindow.h"

#include <QApplication>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QCoreApplication::setApplicationName("Kamotsu");

    QCoreApplication::setOrganizationName("Madison Wass");
    QCoreApplication::setOrganizationDomain("maddiekaze.dev");
    QCoreApplication::setApplicationName(QCoreApplication::translate("Kamotsu", "Kamotsu"));

    QTranslator translator;
    if (translator.load(QLocale(), "Kamotsu", "_", ":/i18n")) {
        a.installTranslator(&translator);
    }

    QGuiApplication::setApplicationDisplayName(QCoreApplication::translate("Kamotsu", "Kamotsu"));

    KMMainWindow w;
    w.show();
    return QApplication::exec();
}