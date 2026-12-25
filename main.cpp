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

    QTranslator translator;
    if (translator.load(QLocale(), "Kamotsu", "_", ":/i18n")) {
        a.installTranslator(&translator);
    }

    QGuiApplication::setApplicationDisplayName(QObject::tr("KamotsuName", "Kamotsu"));

    KMMainWindow w;
    w.show();
    return QApplication::exec();
}
