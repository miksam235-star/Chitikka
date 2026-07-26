#include <QApplication>
#include "selfiewindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    SelfieWindow window;
    window.show();

    return app.exec();
}
