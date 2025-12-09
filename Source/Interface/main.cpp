// #include "Devices_Controller.h"
// #include "Network/ComPortsList.h"
// #include "Network/SerialCommunicationFT.h"
// #include "Main_ViewModel.h"
// #include <QGuiApplication>
// #include <QQmlApplicationEngine>
// #include <QQmlContext>
// #include <QtSvg>
// #include <QFile>
// #include <QTextStream>
// #include "SerialConnection_Controller.h"
// #include "TestResult_Controller.h"
// #include "Configuration_Controller.h"
// // inclua apenas a versão correta do Translation_Controller
// #include "../Utils/Translation_Controller.h"



// int main(int argc, char *argv[])
// {
//     QGuiApplication app(argc, argv);
//     QQmlApplicationEngine engine;
//     QString configFileName = ":/Assets/config.xml";
//     Configuration_Controller m_configController;
//     if(!m_configController.loadConfig(configFileName))
//     {
//         qDebug() << "Erro ao ler o arquivo de configuração.";
//     }

//     TestResult_Controller m_testResultController;
//     SerialConnection_Controller m_serialConnectionController;
//     Devices_Controller m_Controller(&m_testResultController, &m_configController, &m_serialConnectionController, nullptr);
//     // viewmodel principal
//     Main_ViewModel m_mainViewModel (&m_Controller);
//     m_mainViewModel.setSwitchThemeChecked(m_configController.isDarkThemeEnabled());
//     m_mainViewModel.colorConfigVM()->switchState(m_configController.isDarkThemeEnabled());
//     m_mainViewModel.setIdentifierValue(m_configController.getIdentifier());
//     engine.rootContext()->setContextProperty("mainVM", &m_mainViewModel);
//     // conecta para garantir que a QML foi carregada corretamente
//     const QUrl url(QStringLiteral("qrc:/MainScreen.qml"));
//     QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
//                      &app, [url](QObject *obj, const QUrl &objUrl) {
//                          if (!obj && url == objUrl)
//                              QCoreApplication::exit(-1);
//                      }, Qt::QueuedConnection);

//     // instancia o controller de tradução e expõe para o QML
//     Translation_Controller translator(&engine);
//     engine.rootContext()->setContextProperty("translatorItem", &translator);
//     qDebug() << "translatorItem set in context";
//     // carregue apenas a QML principal (certifique-se que /MainScreen.qml é a correta)
//     engine.load(url);
//     return app.exec();
// }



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
// inclua apenas a versão correta do Translation_Controller
#include "../Utils/Translation_Controller.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // meta-infos (opcional, mas bom)
    QCoreApplication::setOrganizationName("FuelTech");
    QCoreApplication::setApplicationName("Interface");

    // 1) Criar o engine QML (não carregar ainda)
    QQmlApplicationEngine engine;

    // 2) Instanciar o Translation_Controller ANTES de quaisquer objetos que possam usar tr()/qsTr()
    //    Passamos o engine para que ele possa chamar engine.retranslate() quando trocar idioma.
    Translation_Controller translationController(&engine, &app);

    // (Opcional) — Expor o translationController logo de cara para o contexto QML
    engine.rootContext()->setContextProperty("translatorItem", &translationController);
    qDebug() << "translatorItem set in context";

    // 3) Agora criar os controllers / viewmodels que podem depender de traduções
    QString configFileName = ":/Assets/config.xml";
    Configuration_Controller m_configController;
    if (!m_configController.loadConfig(configFileName)) {
        qDebug() << "Erro ao ler o arquivo de configuração.";
    }

    TestResult_Controller m_testResultController;
    SerialConnection_Controller m_serialConnectionController;
    Devices_Controller m_Controller(&m_testResultController, &m_configController, &m_serialConnectionController, nullptr);

    // viewmodel principal
    Main_ViewModel m_mainViewModel(&m_Controller);
    m_mainViewModel.setSwitchThemeChecked(m_configController.isDarkThemeEnabled());
    m_mainViewModel.colorConfigVM()->switchState(m_configController.isDarkThemeEnabled());
    m_mainViewModel.setIdentifierValue(m_configController.getIdentifier());

    // 4) Expor outros objetos para QML (antes de engine.load)
    engine.rootContext()->setContextProperty("mainVM", &m_mainViewModel);
    // Se tiver outros objetos/VMs: engine.rootContext()->setContextProperty("nome", &obj);
    // depois de engine.rootContext()->setContextProperty("mainVM", &m_mainViewModel);
    QObject::connect(&translationController,
                     &Translation_Controller::languageChanged,
                     &m_mainViewModel,
                     &Main_ViewModel::onLanguageChanged);


    // 5) Preparar conexão para garantir que a QML foi carregada corretamente
    const QUrl url(QStringLiteral("qrc:/MainScreen.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
                         if (!obj && url == objUrl)
                             QCoreApplication::exit(-1);
                     }, Qt::QueuedConnection);

    // 6) Agora carregue a QML principal
    engine.load(url);

    return app.exec();
}
