class Translation_Controller : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
    Q_PROPERTY(bool invertedTitles READ invertedTitles WRITE setInvertedTitles NOTIFY invertedTitlesChanged)
    Q_PROPERTY(QString emptyString READ emptyString NOTIFY emptyStringChanged)

public:
    Translation_Controller(QQmlApplicationEngine* engine, FTTypes::Languages_Enum startupLanguage, GlobalInfo_Controller* globalInfo);
    Translation_Controller(QQmlApplicationEngine* engine, GlobalInfo_Controller* globalInfo);

    Q_INVOKABLE void setLanguage(const QString &language);
    Q_INVOKABLE QString language() const;

    bool invertedTitles() const;
    void setInvertedTitles(bool value);
    QString emptyString() const;

signals:
    void languageChanged();
    void invertedTitlesChanged();
    void emptyStringChanged();

private:
    struct {
        QTranslator translator_en;
        QTranslator translator_es;
        QTranslator translator_fr;
        QTranslator translator_de;
        QTranslator translator_pt;
        QStringList languagesEnum = { "pt", "en", "es", "fr", "de" };
    } m_translators;

    bool m_InvertedTitles = false;
    FTTypes::Languages_Enum m_language;
    QQmlApplicationEngine* m_engine;
    GlobalInfo_Controller* m_globalInfo;
};