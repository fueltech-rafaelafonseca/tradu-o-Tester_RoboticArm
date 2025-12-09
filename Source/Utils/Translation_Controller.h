#pragma once

#include <QObject>
#include <QString>
#include <QTranslator>
#include <QQmlApplicationEngine> // requer QT += qml no .pro
#include "FTTypes.h"



class Translation_Controller : public QObject {
    Q_OBJECT
    Q_PROPERTY(int language READ language WRITE setLanguage NOTIFY languageChanged)
    Q_PROPERTY(bool invertedTitles READ invertedTitles NOTIFY invertedTitlesChanged)
    Q_PROPERTY(QString emptyString READ emptyString NOTIFY emptyStringChanged)
public:
    void installTranslatorFor(const QString &lang); // "en", "pt", "es"

public:
    explicit Translation_Controller(QQmlApplicationEngine* engine, QObject* parent = nullptr);

    int language() const { return static_cast<int>(m_language); }

    // Tornar setLanguage chamável do QML
    Q_INVOKABLE void setLanguage(int lang);

    bool invertedTitles() const { return m_invertedTitles; }
    QString emptyString() const { return m_emptyString; }

    // mantive este método auxiliar invocável também (opcional)
    Q_INVOKABLE void selectLanguageByEnum(int lang);

signals:
    void languageChanged();
    void invertedTitlesChanged();
    void emptyStringChanged();

private:
    QQmlApplicationEngine* m_engine = nullptr;
    QTranslator m_translator_en;
    QTranslator m_translator_es;
    QTranslator m_translator_pt;
    FTTypes::Languages_Enum m_language = FTTypes::Portuguese;
    bool m_invertedTitles = false;
    QString m_emptyString;

    void loadTranslators();
    void applyTranslatorForLang(FTTypes::Languages_Enum lang);
};
