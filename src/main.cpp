#include <QApplication>

#include "dste/AppInfo.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);

    QCoreApplication::setApplicationName(QString::fromUtf8(dste::kApplicationName));
    QCoreApplication::setApplicationVersion(QString::fromUtf8(dste::kApplicationVersion));

    MainWindow mainWindow;
    mainWindow.show();

    return QApplication::exec();
}