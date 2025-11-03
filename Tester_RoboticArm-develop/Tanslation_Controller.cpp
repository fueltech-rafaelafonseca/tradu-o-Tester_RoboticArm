Translation_Controller::Translation_Controller(QQmlApplicationEngine* engine, FTTypes::Languages_Enum startupLanguage, GlobalInfo_Controller* globalInfo)
    : m_engine(engine), m_globalInfo(globalInfo), m_language(startupLanguage)
{
    setLanguage(m_translators.languagesEnum.at(static_cast<int>(startupLanguage)));
}

Translation_Controller::Translation_Controller(QQmlApplicationEngine* engine, GlobalInfo_Controller* globalInfo)
    : m_engine(engine), m_globalInfo(globalInfo)
{
    setLanguage("pt"); // idioma padrão
}

void Translation_Controller::setLanguage(const QString &language) {
    QCoreApplication::removeTranslator(&m_translators.translator_en);
    QCoreApplication::removeTranslator(&m_translators.translator_es);
    QCoreApplication::removeTranslator(&m_translators.translator_fr);
    QCoreApplication::removeTranslator(&m_translators.translator_de);
    QCoreApplication::removeTranslator(&m_translators.translator_pt);

    if (language == "en") {
        m_translators.translator_en.load(":/Translations/app_en.qm");
        QCoreApplication::installTranslator(&m_translators.translator_en);
        m_InvertedTitles = true;
        m_language = FTTypes::Languages_Enum::English;
    } else if (language == "es") {
        m_translators.translator_es.load(":/Translations/app_es.qm");
        QCoreApplication::installTranslator(&m_translators.translator_es);
        m_language = FTTypes::Languages_Enum::Spanish;
    } else if (language == "fr") {
        m_translators.translator_fr.load(":/Translations/app_fr.qm");
        QCoreApplication::installTranslator(&m_translators.translator_fr);
        m_language = FTTypes::Languages_Enum::French;
    } else if (language == "de") {
        m_translators.translator_de.load(":/Translations/app_de.qm");
        QCoreApplication::installTranslator(&m_translators.translator_de);
        m_language = FTTypes::Languages_Enum::German;
    } else {
        m_translators.translator_pt.load(":/Translations/app_pt.qm");
        QCoreApplication::installTranslator(&m_translators.translator_pt);
        m_language = FTTypes::Languages_Enum::Portuguese;
    }

    emit languageChanged();
    emit invertedTitlesChanged();
    emit emptyStringChanged();
    m_engine->retranslate();
}

QString Translation_Controller::language() const {
    return m_translators.languagesEnum.at(static_cast<int>(m_language));
}

bool Translation_Controller::invertedTitles() const {
    return m_InvertedTitles;
}

void Translation_Controller::setInvertedTitles(bool value) {
    if (m_InvertedTitles != value) {
        m_InvertedTitles = value;
        emit invertedTitlesChanged();
    }
}

QString Translation_Controller::emptyString() const {
    return "";
}