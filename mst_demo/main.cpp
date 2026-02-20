#include "mstdemowindow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MSTDemoWindow window;
    window.show();
    return app.exec();
}
