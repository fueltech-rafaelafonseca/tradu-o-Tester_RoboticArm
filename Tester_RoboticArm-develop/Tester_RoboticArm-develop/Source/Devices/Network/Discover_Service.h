#ifndef DISCOVER_SERVICE_H
#define DISCOVER_SERVICE_H

#include "Typedefs.h"
#include <QByteArray>
#include <QList>
#include <QObject>
#include <QTimer>
#include <QUdpSocket>
#include <QtGlobal>
#include "Identity/Identity_Model.h"

class Discover_Service : public QObject
{
    Q_OBJECT

public:

    typedef enum
    {
        DataPacket_V1,
    } DataPacket_Ver;

    typedef enum
    {
        DataPacket_CBOR,
        DataPacket_ByteArray,
    } DataPacket_Type;

    Discover_Service(FTTypes::Network_DeviceRole role = FTTypes::NetworkRole_None,
                     FTTypes::Network_ConectionTypes conecType = FTTypes::Connect_None,
                     quint16 conectPort = 1024,
                     Identity_Model* identity = nullptr);

    void timming_Proc(void);

signals:
    void onDeviceFound(FTTypes::Devices device,
                       FTTypes::Network_ConectionTypes conectType,
                       QHostAddress ip,
                       quint16 port,
                       QString SerialNr,
                       QString nickName);

protected:
    void receiveBroadcast();
    void sendBroadcast();
    void updateAddresses();
    bool isLocalHostAddress(const QHostAddress &address) const;
    void updateDatagram();

    QUdpSocket m_broadcastSocket;
    FTTypes::Network_DeviceRole m_deviceRole;

    QList<QHostAddress> m_broadcastAddresses;
    QList<QHostAddress> m_ipAddresses;
    QByteArray m_datagram;
    FTTypes::Network_ConectionTypes m_conecType;
    quint16 m_conectPort;
    qint64 m_timeStamp;
    DataPacket_Type m_PacketType;
    Identity_Model* m_identity;

    static const qint64 BroadcastInterval = 1000;
    static const unsigned BroadcastPort = 45000;
    static const DataPacket_Ver DataPacketVersion = DataPacket_V1;

};

#endif // DISCOVER_SERVICE_H
