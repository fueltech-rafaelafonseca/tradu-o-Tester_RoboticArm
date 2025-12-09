#include "Configuration_Controller.h"

Configuration_Controller::Configuration_Controller()
//    :
//    m_configFileName(configFileName)
{
//    loadConfig();
}

bool Configuration_Controller::isDarkThemeEnabled() const
{
    return m_darkTheme;
}

QString Configuration_Controller::getIdentifier() const
{
    return m_identifier;
}

void Configuration_Controller::setDarkThemeEnabled(bool enable)
{
    m_darkTheme = enable;
    saveConfig();
}

void Configuration_Controller::setIdentifier(const QString &newIdentifier)
{
    m_identifier = newIdentifier;
    saveConfig();
}

bool Configuration_Controller::loadConfig(const QString &configFileName)
{
    QXmlStreamReader xml;
    m_configFileName = configFileName;
    m_file.setFileName(configFileName);

    if (!m_file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open file:" << m_configFileName;
        return false;
    }

    xml.setDevice(&m_file);

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlDataConfig data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
            }

            if (data.startElementName == "config")
            {
                readConfig(xml);
            }
            else
            {
                return false;
                break;
            }
            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);
        }
    }

    if (xml.hasError())
    {
        qDebug() << "XML error:" << xml.errorString();
        return false;
    }

    m_file.close();
    return true;
}

void Configuration_Controller::saveConfig()
{
    QFile file(m_configFileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QXmlStreamWriter xmlWriter(&file);
        xmlWriter.setAutoFormatting(true);  // Opcional: formatação automática do XML

        xmlWriter.writeStartDocument();
        xmlWriter.writeStartElement("config");

        // Escreve o elemento darkTheme
        xmlWriter.writeStartElement("darkTheme");
        xmlWriter.writeCharacters(m_darkTheme ? "true" : "false");
        xmlWriter.writeEndElement();

        // Escreve o elemento identifier
        xmlWriter.writeStartElement("identifier");
        xmlWriter.writeCharacters(m_identifier);
        xmlWriter.writeEndElement();

        // Finaliza o elemento config
        xmlWriter.writeEndElement();
        xmlWriter.writeEndDocument();

        file.close();
    }
}

void Configuration_Controller::readConfig(QXmlStreamReader &xml)
{
    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlDataConfig data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
            }

            if (data.startElementName == "darkTheme")
            {
                xml.readNext();
                data.text = xml.text().toString();
                if(data.text == "true")
                {
                    m_darkTheme = true;
                }
                else
                {
                    m_darkTheme = false;
                }
            }

            else if (data.startElementName == "identifier")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_identifier = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "identifier")
            {
                break;
            }
        }
    }
}
