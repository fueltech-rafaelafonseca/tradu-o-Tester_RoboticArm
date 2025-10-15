#include "TestResult_Controller.h"

TestResult_Controller::TestResult_Controller()
    :
    m_worker()
{
    connect(&m_worker, &QTimer::timeout, this, &TestResult_Controller::run);
    m_worker.start(1000);
    m_isApiOnline = false;
}

void TestResult_Controller::sendResultToDatabase(TestResult* testResult)
{
    QJsonObject _json = testResult->toJson();
    if(m_isApiOnline)
    {
        postTestResult(_json);
//        qDebug() << "Enviado para o DB";
    }
    else
    {
        saveResultInLocalStorage(_json);
    }
}

void TestResult_Controller::saveResultInLocalStorage(QJsonObject testResultJson)
{
    QJsonDocument _jsonDocument(testResultJson);

    QString _jsonString = _jsonDocument.toJson(QJsonDocument::Indented);

    QDateTime currentDateTime = QDateTime::currentDateTime();

#ifdef Q_OS_LINUX
    QString fileName = QString("/opt/VisionFT/bin/TestResults/TestResult_%1_%2.json")
                           .arg(currentDateTime.toString("yyyy.MM.dd_HH.mm.ss"))
                           .arg(currentDateTime.toString("zzz"));
#else
    QString fileName = QString("TestResults/TestResult_%1_%2.json")
                           .arg(currentDateTime.toString("yyyy.MM.dd_HH.mm.ss"))
                           .arg(currentDateTime.toString("zzz"));
#endif


    QFile file(fileName);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream stream(&file);
        stream << _jsonString;
        file.close();
//        qDebug() << "JSON salvo com sucesso!";
    }
    else
    {
//        qDebug() << "Erro ao salvar o JSON";
    }
}

void TestResult_Controller::sendOldestJsonToDatabase()
{
    // Diretório onde os arquivos JSON estão armazenados
#ifdef Q_OS_LINUX
    QString directoryPath = "/opt/VisionFT/bin/TestResults";
#else
    QString directoryPath = "TestResults";
#endif

    // Verificar se o diretório existe
    QDir directory(directoryPath);
    if (!directory.exists()) {
//        qDebug() << "O diretório não existe.";
        return;
    }

    // Listar os arquivos JSON no diretório
    QStringList fileList = directory.entryList(QStringList() << "*.json", QDir::Files);


    // Ordenar a lista de arquivos pelo nome (considerando que o formato seja consistente)
    fileList.sort();

    // Obter o caminho completo do arquivo mais antigo
    QString oldestFilePath = directory.absoluteFilePath(fileList.first());

    // Carregar o JSON do arquivo mais antigo
    QFile oldestFile(oldestFilePath);
    if (!oldestFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
//        qDebug() << "Erro ao abrir o arquivo mais antigo:" << oldestFilePath;
        return;
    }

    QByteArray jsonBytes = oldestFile.readAll();
    oldestFile.close();

    // Converter os dados JSON para UTF-8
    QString jsonString = QString::fromLocal8Bit(jsonBytes);

    // Converter os dados JSON em um objeto JSON
    QJsonParseError parseError;
    QJsonDocument jsonDocument = QJsonDocument::fromJson(jsonString.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError) {
//        qDebug() << "Erro ao analisar o JSON mais antigo:" << parseError.errorString();
        return;
    }

    QJsonObject json = jsonDocument.object();

    // Enviar o JSON mais antigo para o banco de dados ou salvar no armazenamento local, conforme necessário
    if (m_isApiOnline)
    {
        postTestResult(json);
        m_isApiOnline = checkApi();

        if(m_isApiOnline)
        {
            qDebug() << "JSON mais antigo enviado para o banco de dados.";
            // Excluir o arquivo após o envio bem-sucedido
            if (QFile::remove(oldestFilePath))
            {
    //                qDebug() << "Arquivo mais antigo excluído com sucesso:" << oldestFilePath;
            }
            else
            {
    //                qDebug() << "Erro ao excluir o arquivo mais antigo:" << oldestFilePath;
            }
        }
    }
    else
    {
        saveResultInLocalStorage(json);
        qDebug() << "JSON mais antigo salvo no armazenamento local.";
    }
}

void TestResult_Controller::run(void)
{
    // Verifique a API
    m_isApiOnline = checkApi();

    // Verifique se há um arquivo local
    m_isLocalFileExists = checkLocalFile();
    if(m_isLocalFileExists && m_isApiOnline)
    {
        sendOldestJsonToDatabase();
    }
}

bool TestResult_Controller::checkApi()
{
    isApiOnline();

    if(haveReplyError())
    {
        emit apiOnline(false);
        return false;
    }
    else
    {
        emit apiOnline(true);
        return true;
    }
}

bool TestResult_Controller::checkLocalFile()
{
    // Diretório a ser verificado
#ifdef Q_OS_LINUX
    QDir directory("/opt/VisionFT/bin/TestResults");
    if (!directory.exists())
    {
        directory.mkpath(".");
    }
#else
    QDir directory("TestResults");
    if (!directory.exists())
    {
        directory.mkdir(".");
    }
#endif

    // Verificar se o diretório existe
    if (!directory.exists())
    {
        qDebug() << "O diretório não existe.";
    }

    // Listar os arquivos no diretório
    QStringList fileList = directory.entryList(QDir::Files);

    // Verificar se há arquivos no diretório
    if (fileList.isEmpty())
    {
//        qDebug() << "Não há arquivos no diretório.";
        return false;
    }
    else
    {
//        qDebug() << "Arquivos encontrados no diretório:";

        return true;
    }
}
