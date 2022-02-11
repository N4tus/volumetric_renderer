#include <QApplication>
#include <QLabel>
#include <QSurfaceFormat>
#include "ui/MainApp.h"

int main(int argc, char *argv[]) {
    QApplication a{argc, argv};
    auto f{ QSurfaceFormat::defaultFormat() };
    f.setMajorVersion(4);
    f.setMinorVersion(5);
    f.setRenderableType(QSurfaceFormat::OpenGL);
    f.setProfile(QSurfaceFormat::CompatibilityProfile);
    f.setOption(QSurfaceFormat::DeprecatedFunctions, true);
    QSurfaceFormat::setDefaultFormat(f);

    MainApp app{};
    app.show();
    return QApplication::exec();
}
