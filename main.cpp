#include <QApplication>
#include "MainWindow.h"
#include "DatabaseWorker.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qRegisterMetaType<Record>("Record");
    qRegisterMetaType<QList<Record>>("QList<Record>");

    MainWindow w;
    w.show();
    return a.exec();
}