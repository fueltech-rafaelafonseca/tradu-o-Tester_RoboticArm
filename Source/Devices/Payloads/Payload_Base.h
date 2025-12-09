#ifndef PAYLOAD_BASE_H
#define PAYLOAD_BASE_H

#include <QByteArray>
#include <cstdint>

class Payload_Base
{
public:
    enum PayloadType
    {
        Unknown,
        Identification,

    };

    explicit Payload_Base(PayloadType type, uint8_t group, uint8_t command);
    virtual ~Payload_Base() {}

    virtual bool FromStream(QByteArray &payload) = 0;
    virtual void ToStream(QByteArray &payload) = 0;

    PayloadType Type();
    uint8_t Group();
    uint8_t Command();

private:
    PayloadType m_type;
    uint8_t m_group;
    uint8_t m_command;

};

#endif // PAYLOAD_BASE_H
