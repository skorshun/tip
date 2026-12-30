#include "app/Application.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName("tip");
    QApplication::setApplicationName("tip");
    QApplication::setApplicationVersion("0.1.0");
    QApplication::setStyle("Fusion"); // одинаковый вид на Windows, macOS и Linux
    QApplication::setWindowIcon(QIcon(":/themes/classic/icons/app.svg"));

    Application tip;
    tip.start();
    return QApplication::exec();
}
