#include "Discover_Service.h"

#include <QtNetwork>

Discover_Service::Discover_Service(FTTypes::Network_DeviceRole role,
                                   FTTypes::Network_ConectionTypes conecType,
                                   quint16 conectPort,
                                   Identity_Model* identity) :
    m_deviceRole(role),
    m_conecType(conecType),
    m_conectPort(conectPort),
    m_PacketType(Discover_Service::DataPacket_Type::DataPacket_ByteArray),
    m_identity(identity)
{
    updateAddresses();

    if (m_deviceRole == FTTypes::NetworkRole_Client)
    {
        m_broadcastSocket.bind(QHostAddress::Any, BroadcastPort, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);
        connect(&m_broadcastSocket, &QUdpSocket::readyRead, this, &Discover_Service::receiveBroadcast);
    }
    else if (m_deviceRole == FTTypes::NetworkRole_Server)
    {
        updateDatagram();
    }
    m_timeStamp = QDateTime::currentMSecsSinceEpoch();
}

void Discover_Service::timming_Proc()
{
    if (m_deviceRole == FTTypes::NetworkRole_Server)
    {
        if ((QDateTime::currentMSecsSinceEpoch() - m_timeStamp) >= BroadcastInterval)
        {
            sendBroadcast();
        }
    }
}

void Discover_Service::updateAddresses()
{
    m_broadcastAddresses.clear();
    m_ipAddresses.clear();
    const QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
    for (const QNetworkInterface &interface : interfaces)
    {
        const QList<QNetworkAddressEntry> entries = interface.addressEntries();
        for (const QNetworkAddressEntry &entry : entries)
        {
            QHostAddress broadcastAddress = entry.broadcast();
            if (broadcastAddress != QHostAddress::Null && entry.ip() != QHostAddress::LocalHost)
            {
//                qDebug() << "<Discover_Serice> Broadcast " << broadcastAddress;
//                qDebug() << "<Discover_Serice> Netmask " << entry.netmask();
                m_broadcastAddresses << broadcastAddress;
                m_ipAddresses << entry.ip();
            }
        }
    }
}

bool Discover_Service::isLocalHostAddress(const QHostAddress &address) const
{
    for (const QHostAddress &localAddress : m_ipAddresses)
    {
        if (address.isEqual(localAddress))
        {
            return true;
        }
    }
    return false;
}

void Discover_Service::updateDatagram()
{
    if (m_PacketType == Discover_Service::DataPacket_Type::DataPacket_CBOR)
    {
        QCborStreamWriter writer(&m_datagram);
        writer.startArray();
        writer.append("FT700");
        writer.append(DataPacketVersion);
        writer.append(m_conecType);
        writer.append(m_conectPort);
        writer.endArray();
    }
    else
    {
        m_datagram.clear();
        m_datagram.append('F');
        m_datagram.append('T');
        m_datagram.append('7');
        m_datagram.append('0');
        m_datagram.append('0');
        m_datagram.append((uint8_t)(DataPacketVersion >> 8));
        m_datagram.append((uint8_t)(DataPacketVersion));
        m_datagram.append((uint8_t)(m_conecType >> 8));
        m_datagram.append((uint8_t)(m_conecType));
        m_datagram.append((uint8_t)(m_conectPort >> 8));
        m_datagram.append((uint8_t)(m_conectPort));
        int _snLength = m_identity->SerialNumber().length();
        m_datagram.append((uint8_t)(_snLength >> 8));
        m_datagram.append((uint8_t)(_snLength));
        m_datagram.append(m_identity->SerialNumber().toUtf8());
        int _nickLength = m_identity->NickName().length();
        m_datagram.append((uint8_t)(_nickLength >> 8));
        m_datagram.append((uint8_t)(_nickLength));
        m_datagram.append(m_identity->NickName().toUtf8());
    }
}

void Discover_Service::sendBroadcast()
{
    bool validBroadcastAddresses = true;
    for (const QHostAddress &address : qAsConst(m_broadcastAddresses))
    {
        if (m_broadcastSocket.writeDatagram(m_datagram, address, BroadcastPort) == -1)
        {
            validBroadcastAddresses = false;
        }
//        else
//        {
//            qDebug() << "<Discover_Serice> Sent address " << address;
//        }
    }

    if (!validBroadcastAddresses)
    {
        updateAddresses();
    }
}

void Discover_Service::receiveBroadcast()
{
    while (m_broadcastSocket.hasPendingDatagrams())
    {
        QHostAddress senderIp;
        quint16 senderPort;
        FTTypes::Network_ConectionTypes conectType;
        quint16 conectPort;
        DataPacket_Ver protocolVer;
        FTTypes::Devices device;
        QByteArray datagram;
        datagram.resize(m_broadcastSocket.pendingDatagramSize());
        if (m_broadcastSocket.readDatagram(datagram.data(), datagram.size(), &senderIp, &senderPort) == -1)
        {
            continue;
        }

//        if (isLocalHostAddress(senderIp))
//        {
//            continue;
//        }

        if (m_PacketType == Discover_Service::DataPacket_Type::DataPacket_CBOR)
        {
            // decode the datagram
            QCborStreamReader reader(datagram);
            if (reader.lastError() != QCborError::NoError || !reader.isArray())
            {
                continue;
            }
    //        if (!reader.isLengthKnown())
    //        {
    //            continue;
    //        }
    //        if (reader.length() != 1)
    //        {
    //            continue;
    //        }

            reader.enterContainer();
            if (reader.lastError() != QCborError::NoError || !reader.isString())
            {
                continue;
            }

            QString _data;
            auto _reader = reader.readString();
            while (_reader.status == QCborStreamReader::Ok)
            {
                _data.append(_reader.data);
                _reader = reader.readString();
            }
            if (_data != "FT700")
            {
                continue;
            }
            device = FTTypes::Device_FT700;

            if (reader.lastError() != QCborError::NoError || !reader.isUnsignedInteger())
            {
                continue;
            }
            protocolVer = static_cast<DataPacket_Ver>(reader.toInteger());

            if (protocolVer == DataPacket_V1)
            {
                reader.next();
                if (reader.lastError() != QCborError::NoError || !reader.isUnsignedInteger())
                {
                    continue;
                }
                conectType = static_cast<FTTypes::Network_ConectionTypes>(reader.toInteger());

                reader.next();
                if (reader.lastError() != QCborError::NoError || !reader.isUnsignedInteger())
                {
                    continue;
                }
                conectPort = reader.toInteger();

                emit onDeviceFound(device, conectType, senderIp, conectPort, QString(""), QString(""));
            }
        }
        else
        {
            int _pos = datagram.indexOf("FT700", 0);
            if (_pos >= 0)
            {
                int _datagram_size = datagram.size() - _pos;
                if (_datagram_size >= 11)
                {
                    device = FTTypes::Device_FT700;
                    protocolVer = static_cast<DataPacket_Ver>((((uint16_t)datagram[5]) << 8) + (uint16_t)datagram[6]);
                    if (protocolVer == DataPacket_V1)
                    {
                        conectType = static_cast<FTTypes::Network_ConectionTypes>((((uint16_t)datagram[7]) << 8) + (uint16_t)datagram[8]);
                        conectPort = (((uint16_t)datagram[9]) << 8) + (uint16_t)datagram[10];

                        int _snLength = (((uint16_t)datagram[11]) << 8) + (uint16_t)datagram[12];
                        if (_datagram_size >= (13 + _snLength + 2))
                        {
                            QString _serialNr(datagram.mid(13, _snLength));

                            int _nextData = 13 + _snLength;
                            int _nickLength = (((uint16_t)datagram[_nextData]) << 8) + (uint16_t)datagram[_nextData + 1];

                            if (_datagram_size >= (13 + _snLength + 2 + _nickLength))
                            {
                                QString _nickName(datagram.mid(_nextData + 2, _nickLength));
                                emit onDeviceFound(device, conectType, senderIp, conectPort, _serialNr, _nickName);
                            }
                        }
                    }
                }
                else
                {
                    continue;
                }
            }
            else
            {
                continue;
            }
        }
    }
}
