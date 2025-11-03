#ifndef WIFI_ITEM_VIEWMODEL_H
#define WIFI_ITEM_VIEWMODEL_H

#include <QObject>
#include "ObjectListModel.h"

class WiFi_Item_ViewModel : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Wifi_Item)

    Q_PROPERTY(QString SSI READ SSIGet WRITE SSISet NOTIFY SSIChanged)
    Q_PROPERTY(QString BSSI READ BSSIGet WRITE BSSISet NOTIFY BSSIChanged)
    Q_PROPERTY(QString Rate READ RateGet WRITE RateSet NOTIFY RateChanged)
    Q_PROPERTY(QString Signal READ SignalGet WRITE SignalSet NOTIFY SignalChanged)
    Q_PROPERTY(int Bars READ BarsGet WRITE BarsSet NOTIFY BarsChanged)
    Q_PROPERTY(QString Security READ SecurityGet WRITE SecuritySet NOTIFY SecurityChanged)
    Q_PROPERTY(bool Connected READ ConnectedGet WRITE ConnectedSet NOTIFY ConnectedChanged)

public:
    explicit WiFi_Item_ViewModel(QObject *parent = nullptr);
    explicit WiFi_Item_ViewModel(const WiFi_Item_ViewModel &other);

    WiFi_Item_ViewModel& operator=(const WiFi_Item_ViewModel &other);
    bool operator==(const WiFi_Item_ViewModel &other) const;

    void Equal(const WiFi_Item_ViewModel &other);
    bool IsEqual(const WiFi_Item_ViewModel& other) const;

    QString SSI;
    QString BSSI;
    QString Rate;
    QString Signal;
    QString Security;
    int Bars;
    bool Connected;
    bool markedForDeletion;
    bool Connected_Temp;
    int Bars_Temp;

    QString toExpandedDesc();

    const QString &SSIGet() const;
    void SSISet(const QString &newSSI);

    const QString &BSSIGet() const;
    void BSSISet(const QString &newBSSI);

    const QString &RateGet() const;
    void RateSet(const QString &newRate);

    const QString &SignalGet() const;
    void SignalSet(const QString &newSignal);

    const QString &SecurityGet() const;
    void SecuritySet(const QString &newSecurity);

    int BarsGet() const;
    void BarsSet(int newBars);

    bool ConnectedGet() const;
    void ConnectedSet(bool newConnected);

signals:
    void SSIChanged();
    void BSSIChanged();
    void RateChanged();
    void SignalChanged();
    void SecurityChanged();
    void BarsChanged();
    void ConnectedChanged();
};

#endif // WIFI_ITEM_VIEWMODEL_H
