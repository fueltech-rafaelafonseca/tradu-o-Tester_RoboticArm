#ifndef WIFI_VIEWMODEL_H
#define WIFI_VIEWMODEL_H

#include <QObject>
#include <QProcess>
#include <QRegularExpression>
#include "ObjectListModel.h"
#include "WiFi_Item_ViewModel.h"

class WiFi_ViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(ObjectListModel* Networks READ NetworksGet NOTIFY NetworksChanged)
    Q_PROPERTY(bool Scanning READ ScanningGet NOTIFY ScanningChanged)
    Q_PROPERTY(QString Status READ StatusGet WRITE StatusSet NOTIFY StatusChanged)
    Q_PROPERTY(QString ActualIP READ ActualIPGet WRITE ActualIPSet NOTIFY ActualIPChanged)
    Q_PROPERTY(QString ActualIPv6 READ ActualIPv6Get WRITE ActualIPv6Set NOTIFY ActualIPv6Changed)
    Q_PROPERTY(QString ActualMAC READ ActualMACGet WRITE ActualMACSet NOTIFY ActualMACChanged)

public:
    WiFi_ViewModel();

    ~WiFi_ViewModel();

    Q_INVOKABLE void networkConnect(WiFi_Item_ViewModel* network, const QString& password);
    Q_INVOKABLE void scanMode(bool onOff);

    ObjectListModel *NetworksGet();

    bool ScanningGet() const;

    const QString &StatusGet() const;
    void StatusSet(const QString &newStatus);

    const QString &ActualIPGet() const;
    void ActualIPSet(const QString &newActualIP);

    const QString &ActualIPv6Get() const;
    void ActualIPv6Set(const QString &newActualIPv6);

    const QString &ActualMACGet() const;
    void ActualMACSet(const QString &newActualMAC);

signals:
    void NetworksChanged();
    void ScanningChanged();
    void StatusChanged();
    void ActualIPChanged();
    void ActualIPv6Changed();
    void ActualMACChanged();

private slots:
    void Scanner_OnFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void Connector_OnFinished(int exitCode, QProcess::ExitStatus exitStatus);

private:
    void Scanner_AddTestNetwork(void);
    void Scanner_Config(void);
    void Scanner_Refresh(void);
    void WiFi_RefreshConection(void);
    QProcess* m_scanner;
    QProcess* m_connector;

    QTimer m_refreshTimer;
    ObjectListModel m_Networks;
    bool m_Scanning;
    QString m_Status;
    QString m_ActualIP;
    QString m_ActualIPv6;
    QString m_ActualMAC;
    bool m_scanMode;
    QString m_IP;
    QString m_IPv6;
    QString m_MAC;
};

#endif // WIFI_VIEWMODEL_H
