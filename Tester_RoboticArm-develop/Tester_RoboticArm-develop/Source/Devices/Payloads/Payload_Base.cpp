#include "Payload_Base.h"
#include "DataConverters.h"

Payload_Base::Payload_Base(PayloadType type, uint8_t group, uint8_t command) :
    m_type(type),
    m_group(group),
    m_command(command)
{

}

Payload_Base::PayloadType Payload_Base::Type()
{
    return m_type;
}

uint8_t Payload_Base::Group()
{
    return m_group;
}

uint8_t Payload_Base::Command()
{
    return m_command;
}
