#ifndef CONFIGURATION_CONTROLLER_H
#define CONFIGURATION_CONTROLLER_H

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QXmlStreamReader>

typedef struct
{
    QString startElementName;
    QString endElementName;
    QString attributeName;
    QString attributeValue;
    QString text;
}XmlDataConfig;


class Configuration_Controller : public QObject
{
    Q_OBJECT
public:
    explicit Configuration_Controller();
    bool isDarkThemeEnabled() const;
    QString getIdentifier() const;
    void setDarkThemeEnabled(bool enable);
    void setIdentifier(const QString &newIdentifier);
    bool loadConfig(const QString &configFileName);

signals:

private:
    QString m_configFileName;
    bool m_darkTheme;
    QString m_identifier;
    QFile m_file;
    QList<XmlDataConfig> m_xmlData;
    void saveConfig();
    void readConfig(QXmlStreamReader &xml);

};

#endif // CONFIGURATION_CONTROLLER_H
