#include <QApplication>
#include <QSurfaceFormat>
#include <QDir>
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

#ifdef QT_DEBUG
    QDir dir{ QGuiApplication::applicationDirPath() };
    dir.cd("../shader_src");
    QDir::setSearchPaths("shader", QStringList(dir.absolutePath()));
#else
    QDir::setSearchPaths("shader", {":/shader_src"});
#endif

    MainApp app{};
    app.show();
    return QApplication::exec();
}
