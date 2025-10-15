#include "Test_FTCommunicationVerify_USBCommunication.h"

Test_FTCommunicationVerify_USBCommunication::Test_FTCommunicationVerify_USBCommunication(QVector<FT_Prot_V2_Comm *> protocolTesterVec,
                                                                                         FT_Prot_V2_Comm* protocolECU,
                                                                                         Process_Controller* processCtrl,
                                                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester,
                                                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU) :
    RxPackets(),
    m_state(Test_FTCommunicationVerify_USBCommunication::State::Start),
    m_TimeStamp(0),
    m_request(),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU)
{

}

bool Test_FTCommunicationVerify_USBCommunication::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_USBCommunication::State::Start:
        {
            emit Signal_FTCommunicationVerify_USBCommunication_Start();
        }
        break;

        case Test_FTCommunicationVerify_USBCommunication::State::ChannelValidation:
        {

        }
        break;

        case Test_FTCommunicationVerify_USBCommunication::State::SendToOKBuffer:
        {

        }
        break;

        case Test_FTCommunicationVerify_USBCommunication::State::SendToNOKBuffer:
        {

        }
        break;


        case Test_FTCommunicationVerify_USBCommunication::State::End:
        {
            emit Signal_FTCommunicationVerify_USBCommunication_End();
            return true;
            m_state = Test_FTCommunicationVerify_USBCommunication::State::Idle;
        }
        break;

        case Test_FTCommunicationVerify_USBCommunication::State::Idle:
        {

        }
        break;
    }
    return false;
}

void Test_FTCommunicationVerify_USBCommunication::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_USBCommunication* device = static_cast<Test_FTCommunicationVerify_USBCommunication*>(instance);
    device->RxPackets.append(packet);
}
