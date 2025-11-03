#ifndef APISERVICE_H
#define APISERVICE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>

class ApiService : public QObject
{
    Q_OBJECT
public:
    explicit ApiService(QObject *parent = nullptr);
    ~ApiService();

    void getRequest(const QString &url);
    void postRequest(const QString &url, const QJsonObject &data);
    void postTestResult(const QJsonObject &data);
    void errorOnReply(bool error);
    void isApiOnline();
    bool haveReplyError();

signals:
    void requestFinished(QJsonObject result);
    void apiOnlineResult(bool online);

private slots:
    void onNetworkReply(QNetworkReply *reply);
    void onSslErrors(QNetworkReply *reply, const QList<QSslError> &errors);

private:
    QNetworkAccessManager *manager;    
    QNetworkRequest request;

    bool m_replyError;

signals:

};

#endif // APISERVICE_H
