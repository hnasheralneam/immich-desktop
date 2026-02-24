#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName("Hamza Nasher-Alneam");
    app.setOrganizationDomain("hnasheralneam.dev");
    app.setApplicationName("Immich Desktop");
    QCoreApplication::setOrganizationName("Hamza Nasher-Alneam");
    QCoreApplication::setOrganizationDomain("hnasheralneam.dev");
    QCoreApplication::setApplicationName("Immich Desktop");

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("immichclient", "Main");

    return app.exec();
}
