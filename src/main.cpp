#include <QApplication>
#include <QCoreApplication>

#include "dste/AppInfo.h"
#include "dste/core/Logging.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);

    QCoreApplication::setApplicationName(QString::fromUtf8(dste::kApplicationName));
    QCoreApplication::setApplicationVersion(QString::fromUtf8(dste::kApplicationVersion));

    qCInfo(logCore) << "Starting" << QCoreApplication::applicationName()
                    << QCoreApplication::applicationVersion();

    MainWindow mainWindow;
    mainWindow.show();

    const int exitCode = QApplication::exec();

    qCInfo(logCore) << "Application stopped with exit code" << exitCode;

    return exitCode;
}
