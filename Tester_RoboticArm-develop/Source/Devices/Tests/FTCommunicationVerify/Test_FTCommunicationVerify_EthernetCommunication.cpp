#include "Test_FTCommunicationVerify_EthernetCommunication.h"

Test_FTCommunicationVerify_EthernetCommunication::Test_FTCommunicationVerify_EthernetCommunication(FT_Prot_V2_Comm* protocol,
                                                                                                   Process_Controller* processCtrl,
                                                                                                   QObject* parent) :
    QObject(parent),
    RxPackets(),
    m_state(Test_FTCommunicationVerify_EthernetCommunication::State::Start),
    m_protocol(protocol),
    m_TimeStamp(0),
    m_processCtrl(processCtrl),
    m_ProtData()
{

}

void Test_FTCommunicationVerify_EthernetCommunication::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_EthernetCommunication::State::Start:
        {
            emit Signal_FTCommunicationVerify_EthernetCommunication_Start();
        }
        break;

        case Test_FTCommunicationVerify_EthernetCommunication::State::ChannelValidation:
        {

        }
        break;

        case Test_FTCommunicationVerify_EthernetCommunication::State::SendToOKBuffer:
        {

        }
        break;

        case Test_FTCommunicationVerify_EthernetCommunication::State::SendToNOKBuffer:
        {

        }
        break;


        case Test_FTCommunicationVerify_EthernetCommunication::State::End:
        {
            emit Signal_FTCommunicationVerify_EthernetCommunication_End();
        }
        break;

        case Test_FTCommunicationVerify_EthernetCommunication::State::Idle:
        {

        }
        break;
    }
}

IProtocol *Test_FTCommunicationVerify_EthernetCommunication::Protocol()
{
    return m_protocol;
}

void Test_FTCommunicationVerify_EthernetCommunication::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_EthernetCommunication* device = static_cast<Test_FTCommunicationVerify_EthernetCommunication*>(instance);
    device->RxPackets.append(packet);
}
