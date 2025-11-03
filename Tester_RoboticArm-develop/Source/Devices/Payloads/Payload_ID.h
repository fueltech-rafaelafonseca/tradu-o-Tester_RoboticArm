#ifndef PAYLOAD_ID_H
#define PAYLOAD_ID_H

#include "Payload_Base.h"
#include <QByteArray>
#include "IDevice.h"

class Payload_ID : public Payload_Base
{
public:

    explicit Payload_ID();
    explicit Payload_ID(QByteArray &payload);

    bool FromStream(QByteArray &payload) override;
    void ToStream(QByteArray &payload) override;

    IDevice::Devices DeviceGet();
    void DeviceSet(IDevice::Devices dev);

private:
    IDevice::Devices m_device;


};

#endif // PAYLOAD_ID_H
