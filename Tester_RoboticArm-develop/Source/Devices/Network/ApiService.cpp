#include "ApiService.h"

ApiService::ApiService(QObject *parent)
    : QObject{parent}
{
    manager = new QNetworkAccessManager(this);
    connect(manager, &QNetworkAccessManager::sslErrors, this, &ApiService::onSslErrors);
    connect(manager, &QNetworkAccessManager::finished, this, &ApiService::onNetworkReply);
    m_replyError = true;
}

ApiService::~ApiService()
{
    delete manager;
}

void ApiService::getRequest(const QString &url)
{
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("ApiKey", "68ae659598190ad7fc24f1e622b5652a");
    request.setUrl(QUrl(url));
    manager->get(request);
}

void ApiService::postRequest(const QString &url, const QJsonObject &data)
{
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("ApiKey", "398cr9wohfrnocy4w908byrvnw98mtx4oyo9y4j8q39cq4t");

    QJsonDocument doc(data);
    QByteArray jsonData = doc.toJson();

    manager->post(request, jsonData);
}

void ApiService::postTestResult(const QJsonObject &data)
{
    //request.setUrl(QUrl("https://localhost:7159/api/TestesVisionFt/create"));
    request.setUrl(QUrl("https://intranet.fueltech.local/testervisionapi/api/TestesVisionFt/create"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("ApiKey", "398cr9wohfrnocy4w908byrvnw98mtx4oyo9y4j8q39cq4t");

    QJsonDocument doc(data);
    QByteArray jsonData = doc.toJson();

    manager->post(request, jsonData);
}

void ApiService::errorOnReply(bool error)
{
    if (error)
    {
        m_replyError = true;
    }
    else
    {
        m_replyError = false;
    }
}

void ApiService::isApiOnline()
{
    //request.setUrl(QUrl("https://localhost:7159/api/TestesVisionFt/isApiOnline"));
    request.setUrl(QUrl("https://intranet.fueltech.local/testervisionapi/api/TestesVisionFt/isApiOnline"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("ApiKey", "398cr9wohfrnocy4w908byrvnw98mtx4oyo9y4j8q39cq4t");
    manager->get(request);
}

bool ApiService::haveReplyError()
{
    return m_replyError;
}

void ApiService::onNetworkReply(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::NoError)
    {
        QByteArray responseData = reply->readAll();
        QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);
        QJsonObject jsonObject = jsonDoc.object();
        emit requestFinished(jsonObject);
        errorOnReply(false);
    }
    else
    {
        //qDebug() << "Erro na requisição:" << reply->errorString();
        emit requestFinished(QJsonObject());
        errorOnReply(true);
    }

    reply->deleteLater();
}

void ApiService::onSslErrors(QNetworkReply *reply, const QList<QSslError> &errors)
{
    //QList<QSslError> expectedSslErrors;
    //expectedSslErrors.append(QSslError::SelfSignedCertificate);
    //expectedSslErrors.append(QSslError::CertificateUntrusted);
    //reply->ignoreSslErrors(expectedSslErrors);
    Q_UNUSED(errors);
    reply->ignoreSslErrors();
}
