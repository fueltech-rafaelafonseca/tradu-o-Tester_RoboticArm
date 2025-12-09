#include "Translation_Controller.h"
#include <QCoreApplication>
#include <QDebug>
#include <QFile>

Translation_Controller::Translation_Controller(QQmlApplicationEngine* engine, QObject* parent)
    : QObject(parent)
    , m_engine(engine)
{
    loadTranslators();
    applyTranslatorForLang(m_language);
}

void Translation_Controller::loadTranslators()
{
    // logs para diagnóstico
    qDebug() << "Exists en" << QFile::exists(":/Translations/FTTraduz_en.qm");
    qDebug() << "Exists es" << QFile::exists(":/Translations/FTTraduz_es.qm");
    qDebug() << "Exists pt" << QFile::exists(":/Translations/FTTraduz_pt.qm");

    bool loaded_en = m_translator_en.load(":/Translations/FTTraduz_en.qm");

    //
    // Teste rápido: tenta traduzir programaticamente a string que falta
    // Teste com o context correto (provável)
    QString source = "Conectando...";
    QString ctx1 = "Devices_Controller"; // contexto típico usado por tr() em classes
    QString ctx2 = "Devices_Controller.cpp"; // o que você usou antes (incorreto)
    QString t1 = m_translator_en.translate(ctx1.toUtf8().constData(), source.toUtf8().constData());
    QString t2 = m_translator_en.translate(ctx2.toUtf8().constData(), source.toUtf8().constData());
    qDebug() << "Test translate (EN) ctx1:" << ctx1 << "=>'" << t1 << "'";
    qDebug() << "Test translate (EN) ctx2:" << ctx2 << "=>'" << t2 << "'";

    //
    //
    bool loaded_es = m_translator_es.load(":/Translations/FTTraduz_es.qm");
    bool loaded_pt = m_translator_pt.load(":/Translations/FTTraduz_pt.qm");

    // fallback: try to load from disk (app working dir) if resource load failed
    if (!loaded_en) {
        qDebug() << "Resource en.qm not loaded, trying disk Translations/FTTraduz_en.qm";
        if (QFile::exists("Translations/FTTraduz_en.qm")) {
            loaded_en = m_translator_en.load("Translations/FTTraduz_en.qm");
            qDebug() << "Disk load en result:" << loaded_en;
        } else {
            qDebug() << "Disk file Translations/FTTraduz_en.qm not found";
        }
    }
    if (!loaded_es) {
        qDebug() << "Resource es.qm not loaded, trying disk Translations/FTTraduz_es.qm";
        if (QFile::exists("Translations/FTTraduz_es.qm")) {
            loaded_es = m_translator_es.load("Translations/FTTraduz_es.qm");
            qDebug() << "Disk load es result:" << loaded_es;
        } else {
            qDebug() << "Disk file Translations/FTTraduz_es.qm not found";
        }
    }
    if (!loaded_pt) {
        qDebug() << "Resource pt.qm not loaded, trying disk Translations/FTTraduz_pt.qm";
        if (QFile::exists("Translations/FTTraduz_pt.qm")) {
            loaded_pt = m_translator_pt.load("Translations/FTTraduz_pt.qm");
            qDebug() << "Disk load pt result:" << loaded_pt;
        } else {
            qDebug() << "Disk file Translations/FTTraduz_pt.qm not found";
        }
    }

    qDebug() << "Translator load results: en=" << loaded_en << ", es=" << loaded_es << ", pt=" << loaded_pt;
}

void Translation_Controller::applyTranslatorForLang(FTTypes::Languages_Enum lang)
{
    QCoreApplication::removeTranslator(&m_translator_en);
    QCoreApplication::removeTranslator(&m_translator_es);
    QCoreApplication::removeTranslator(&m_translator_pt);

    switch (lang) {
    case FTTypes::English:
        QCoreApplication::installTranslator(&m_translator_en);
        m_invertedTitles = false;
        break;
    case FTTypes::Spanish:
        QCoreApplication::installTranslator(&m_translator_es);
        m_invertedTitles = false;
        break;
    case FTTypes::Portuguese:
    default:
        QCoreApplication::installTranslator(&m_translator_pt);
        m_invertedTitles = false;
        break;
    }

    emit invertedTitlesChanged();

#if QT_VERSION >= QT_VERSION_CHECK(5, 7, 0)
    if (m_engine) m_engine->retranslate(); // força retradução (Qt >= 5.7)
#else
    m_emptyString = QString::number(qrand());
    emit emptyStringChanged();
#endif

    emit languageChanged();
}

void Translation_Controller::setLanguage(int lang)
{
    // converte int para enum de forma segura
    FTTypes::Languages_Enum e = static_cast<FTTypes::Languages_Enum>(lang);
    if (m_language == e) return;
    m_language = e;
    applyTranslatorForLang(m_language);
}

void Translation_Controller::selectLanguageByEnum(int lang)
{
    // wrapper para compatibilidade se você preferir chamar esse nome
    setLanguage(lang);
}
