// orVocApp/main.cpp
#include <QApplication>
#include <QElapsedTimer>
#include <QIcon>
#include <QOpenGLContext>
#include <QPixmap>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QQuickStyle>
#include <QSplashScreen>
#include "vocabmanager.h"
#include "networkclient.h"
#include "applogger.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Fall back to software rendering when OpenGL is unavailable (e.g. broken GLX),
    // unless the user explicitly chose a backend via environment variables.
    if (qEnvironmentVariableIsEmpty("QSG_RHI_BACKEND")
        && qEnvironmentVariableIsEmpty("QT_QUICK_BACKEND")) {
        QOpenGLContext probe;
        if (!probe.create()) {
            qWarning("OpenGL context unavailable, falling back to software rendering");
            QQuickWindow::setGraphicsApi(QSGRendererInterface::Software);
        }
    }

    QQuickStyle::setStyle("Fusion");
    app.setOrganizationName("orVocApp");
    app.setApplicationName("orVocApp");
    AppLogger::clear();
    QIcon appIcon;
    for (const auto &res : {":/qt/qml/orvocapp/icon_16.png",
                            ":/qt/qml/orvocapp/icon_32.png",
                            ":/qt/qml/orvocapp/icon_48.png",
                            ":/qt/qml/orvocapp/icon_64.png",
                            ":/qt/qml/orvocapp/icon_128.png",
                            ":/qt/qml/orvocapp/icon_256.png"})
        appIcon.addFile(res);
    app.setWindowIcon(appIcon);
    app.setDesktopFileName("orVocApp");

    VocabManager vocabManager;
    vocabManager.loadFromJson();

    NetworkClient networkClient;

    QPixmap splashPix(":/qt/qml/orvocapp/splash.png");
    splashPix = splashPix.scaled(splashPix.size() * 0.2, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QSplashScreen splash(splashPix);
    splash.setWindowOpacity(0.6);
    splash.show();

    QElapsedTimer timer;
    timer.start();
    while (timer.elapsed() < 3000) {
        app.processEvents();
    }

    QQmlApplicationEngine engine;

    qmlRegisterSingletonInstance("orvocapp", 1, 0, "VocabManager", &vocabManager);
    qmlRegisterSingletonInstance("orvocapp", 1, 0, "NetworkClient", &networkClient);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("orvocapp", "Main");
    splash.close();

    return app.exec();
}
