#include "Payload_ID.h"
#include "DataConverters.h"

Payload_ID::Payload_ID() :
    Payload_Base(Payload_Base::PayloadType::Identification, 0x00, 0x00),
    m_device(IDevice::Devices::Unknown)
{

}

Payload_ID::Payload_ID(QByteArray &payload) :
    Payload_ID()
{
    FromStream(payload);
}

bool Payload_ID::FromStream(QByteArray &payload)
{
    if (payload.length() > 2)
    {
        int _offset = 0;
        uint16_t _device = DataConverters::ArrayToUInt16(payload, _offset, true);
        if (_device >= (uint16_t)IDevice::Devices::Unknown)
        {
            m_device = IDevice::Devices::Unknown;
        }
        else
        {
            m_device = (IDevice::Devices)_device;
        }
        return true;
    }
    return false;
}

void Payload_ID::ToStream(QByteArray &payload)
{
    int _offset = 0;
    payload.resize(2);
    DataConverters::UInt16ToArray(m_device, payload, _offset, true);
}

IDevice::Devices Payload_ID::DeviceGet()
{
    return m_device;
}

void Payload_ID::DeviceSet(IDevice::Devices dev)
{
    m_device = dev;
}
