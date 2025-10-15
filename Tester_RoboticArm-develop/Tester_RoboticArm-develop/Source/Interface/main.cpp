#include "Devices_Controller.h"
#include "Network/ComPortsList.h"
#include "Network/SerialCommunicationFT.h"
#include "Main_ViewModel.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QtSvg>
#include <QFile>
#include <QTextStream>
#include "SerialConnection_Controller.h"
#include "TestResult_Controller.h"
#include "Configuration_Controller.h"


int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    QString configFileName = ":/Assets/config.xml";

    Configuration_Controller m_configController;
    if(!m_configController.loadConfig(configFileName))
    {
        qDebug() << "Erro ao ler o arquivo de configuração.";
    }       

    TestResult_Controller m_testResultController;
    SerialConnection_Controller m_serialConnectionController;

    Devices_Controller m_Controller(&m_testResultController, &m_configController, &m_serialConnectionController, nullptr);

    // viewmodel principal
    Main_ViewModel m_mainViewModel (&m_Controller);
    m_mainViewModel.setSwitchThemeChecked(m_configController.isDarkThemeEnabled());
    m_mainViewModel.colorConfigVM()->switchState(m_configController.isDarkThemeEnabled());
    m_mainViewModel.setIdentifierValue(m_configController.getIdentifier());
    engine.rootContext()->setContextProperty("mainVM", &m_mainViewModel);

    const QUrl url("qrc:/MainScreen.qml");
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
