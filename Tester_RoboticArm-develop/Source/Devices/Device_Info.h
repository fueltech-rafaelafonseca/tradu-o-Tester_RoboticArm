#ifndef DEVICE_INFO_H
#define DEVICE_INFO_H

#include "Typedefs.h"

#include <QObject>
#include <QtGlobal>
#include <QtCore>
#include <QtNetwork>
#include <functional>

class Device_Info
{
    Q_DECLARE_TR_FUNCTIONS(Network_Device)
public:
    Device_Info(FTTypes::Devices device,
                FTTypes::Network_ConectionTypes conectType,
                QHostAddress ip,
                quint16 port,
                QString serialNr,
                QString nickName
                )
    {
        Clear();
        this->device = device;
        this->conectType = conectType;
        this->ip = ip;
        this->port = port;
        this->SerialNumber = serialNr;
        this->NickName = nickName;
    }
    Device_Info()
    {
        Clear();
    }
    Device_Info(const Device_Info& other)
    {
        Equal(other);
    }

    FTTypes::Protocols protocol;
    FTTypes::Devices device;
    FTTypes::Network_ConectionTypes conectType;
    QHostAddress ip;
    quint16 port;
    quint64 timeStamp;
    bool inUse;
    QString SerialNumber;
    QString NickName;

    void Refresh(void)
    {
        this->timeStamp = QDateTime::currentMSecsSinceEpoch();
    }


    bool TimedOut(quint32 timeout)
    {
        if ((QDateTime::currentMSecsSinceEpoch() - this->timeStamp) > timeout)
        {
            return true;
        }
        return false;
    }

    void Equal(const Device_Info& other)
    {
        this->protocol = other.protocol;
        this->device = other.device;
        this->conectType = other.conectType;
        this->ip = other.ip;
        this->port = other.port;
        this->timeStamp = other.timeStamp;
        this->inUse = other.inUse;
        this->SerialNumber = other.SerialNumber;
        this->NickName = other.NickName;
    }

    bool IsEqual(const Device_Info& other)
    {
        if (this->protocol != other.protocol) return false;
        if (this->device != other.device) return false;
        if (this->conectType != other.conectType) return false;
        if (this->ip != other.ip) return false;
        if (this->port != other.port) return false;
//        if (this->timeStamp != other.timeStamp) return false;
//        if (this->inUse != other.inUse) return false;
        if (this->SerialNumber != other.SerialNumber) return false;
        if (this->NickName != other.NickName) return false;
        return true;
    }

    void Clear()
    {
        this->protocol =  FTTypes::Protocol_None;
        this->device =  FTTypes::Device_None;
        this->conectType = FTTypes::Connect_None;
        this->ip = QHostAddress::LocalHost;
        this->port = 0;
        this->timeStamp = QDateTime::currentMSecsSinceEpoch();
        this->inUse = false;
        this->SerialNumber = QString("");
        this->NickName = QString("");
    }

    Device_Info& operator=(const Device_Info& other)
    {
        Equal(other);
        return *this;
    }
    bool operator==(const Device_Info& other)
    {
        return IsEqual(other);
    }
    bool operator!=(const Device_Info& other)
    {
        return !IsEqual(other);
    }

    QString ipString()
    {
        bool conversionOK = false;
        QHostAddress ip4Address(ip.toIPv4Address(&conversionOK));
        if (conversionOK)
        {
            return ip4Address.toString();
        }
        else
        {
            return ip.toString();
        }
    }

    QString name()
    {
        return deviceName().append(" (").append(ipString()).append(":").append(QString::number(port)).append(")");
    }

    QString deviceName()
    {
        switch(this->device)
        {
            case FTTypes::Device_FT700: return QT_TR_NOOP("FT700");
            case FTTypes::Device_Mobile_App: return QT_TR_NOOP("Aplicativo mobile");
            case FTTypes::Device_Desktop_App: return QT_TR_NOOP("Aplicativo desktop");
            default:return QT_TR_NOOP("Desconhecido");
        }
    }
};

#endif // NETWORK_DEVICE_H
