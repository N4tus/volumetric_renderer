#include <QApplication>
#include <QLabel>
#include "ui/MainApp.h"

int main(int argc, char *argv[]) {
    QApplication a{argc, argv};
    MainApp app{};
    app.show();
    return QApplication::exec();
}
