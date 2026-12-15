#include "ui/MainWindow.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

#include "dste/AppInfo.h"
#include "dste/core/Logging.h"

namespace {
constexpr int kInitialWindowWidth = 1000;
constexpr int kInitialWindowHeight = 650;
} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    qCInfo(logUi) << "Initializing main window";
    setWindowTitle(QStringLiteral("%1 %2").arg(QString::fromUtf8(dste::kApplicationName),
                                               QString::fromUtf8(dste::kApplicationVersion)));

    resize(kInitialWindowWidth, kInitialWindowHeight);

    auto* centralWidget = new QWidget(this);
    auto* layout = new QVBoxLayout(centralWidget);

    auto* welcomeLabel =
        new QLabel(QStringLiteral("Digital Signal Trace Explorer\nProject foundation is ready."),
                   centralWidget);
    welcomeLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(welcomeLabel);
    setCentralWidget(centralWidget);
}
