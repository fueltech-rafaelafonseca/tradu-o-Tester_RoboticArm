#include "Test_FTCommunicationVerify_VideoTest.h"

Test_FTCommunicationVerify_VideoTest::Test_FTCommunicationVerify_VideoTest(FT_Prot_V2_Comm* protocol,
                                                                           Process_Controller* processCtrl,
                                                                           QObject* parent) :
    QObject(parent),
    RxPackets(),
    m_state(Test_FTCommunicationVerify_VideoTest::State::Start),
    m_protocol(protocol),
    m_TimeStamp(0),
    m_processCtrl(processCtrl),
    m_ProtData()
{

}

void Test_FTCommunicationVerify_VideoTest::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_VideoTest::State::Start:
        {
            emit Signal_FTCommunicationVerify_VideoTest_Start();
        }
        break;

        case Test_FTCommunicationVerify_VideoTest::State::ChannelValidation:
        {

        }
        break;

        case Test_FTCommunicationVerify_VideoTest::State::SendToOKBuffer:
        {

        }
        break;

        case Test_FTCommunicationVerify_VideoTest::State::SendToNOKBuffer:
        {

        }
        break;


        case Test_FTCommunicationVerify_VideoTest::State::End:
        {
            emit Signal_FFTCommunicationVerify_VideoTest_End();
        }
        break;

        case Test_FTCommunicationVerify_VideoTest::State::Idle:
        {

        }
        break;
    }
}

IProtocol *Test_FTCommunicationVerify_VideoTest::Protocol()
{
    return m_protocol;
}

void Test_FTCommunicationVerify_VideoTest::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_VideoTest* device = static_cast<Test_FTCommunicationVerify_VideoTest*>(instance);
    device->RxPackets.append(packet);
}
