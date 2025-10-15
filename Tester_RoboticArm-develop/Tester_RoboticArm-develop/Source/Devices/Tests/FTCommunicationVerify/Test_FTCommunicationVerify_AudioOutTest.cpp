#include "Test_FTCommunicationVerify_AudioOutTest.h"

Test_FTCommunicationVerify_AudioOutTest::Test_FTCommunicationVerify_AudioOutTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                 FT_Prot_V2_Comm* protocolECU,
                                                                                 Process_Controller* processCtrl,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                 QVector<TestResult*>& testResultList,
                                                                                 TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTCommunicationVerify_AudioOutTest::State::Start),
    m_channel_state(Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Left_Channel),
    m_TimeStamp(0),
    m_request(),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU),
    m_testResultList(testResultList),
    m_TestResultController(testResultController)
{
    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_B;

    testPass = false;

    m_configFinished = false;
}

bool Test_FTCommunicationVerify_AudioOutTest::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_AudioOutTest::State::Start:
        {
            emit Signal_FTCommunicationVerify_AudioOutTest_Start();
            m_state = Test_FTCommunicationVerify_AudioOutTest::State::ProtocolConfiguration;
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::ProtocolConfiguration:
        {
//            m_protocolECU->ChangeDestiny(m_ProtDataECU, IDevice::ECU_Interface);
            m_testResult.group = groupName;
            m_testResult.name = name;
            m_testResult.lote = lote;
            m_testResult.serie = serie;
            m_configFinished = true;

            if(m_configFinished == true)
            {
                m_state = Test_FTCommunicationVerify_AudioOutTest::State::SendInfoToVCU;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::SendInfoToVCU:
        {
            switch(m_channel_state)
            {
                case Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Left_Channel:
                {
                    m_ECUConfig.channel = Left;
                    m_protocolECU->Test_RequestAudioOutTest(m_ProtDataECU, m_ECUConfig.channel, &m_request);
                    m_state = Test_FTCommunicationVerify_AudioOutTest::State::WaitVCU;
                }
                break;

                case Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Right_Channel:
                {
                    m_ECUConfig.channel = Right;
                    m_protocolECU->Test_RequestAudioOutTest(m_ProtDataECU, m_ECUConfig.channel, &m_request);
                    m_state = Test_FTCommunicationVerify_AudioOutTest::State::WaitVCU;
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTCommunicationVerify_AudioOutTest::State::ResponseValidation;
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::ResponseValidation:
        {
            m_VCUtestResponse = readReponse(&m_request);
            switch(m_channel_state)
            {
                case Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Left_Channel:
                {
                    if(m_VCUtestResponse.result == 0x1)
                    {
                        qDebug() << "Teste de Saída De Áudio Lado Esquerdo Aprovado!";
                        m_state = Test_FTCommunicationVerify_AudioOutTest::State::SendToOKBuffer;
                    }
                    else
                    {
                        qDebug() << "Teste de Saída De Áudio Lado Esquerdo Reprovado!";
                        m_state = Test_FTCommunicationVerify_AudioOutTest::State::SendToNOKBuffer;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Right_Channel:
                {
                    if(m_VCUtestResponse.result == 0x1)
                    {
                        qDebug() << "Teste de Saída De Áudio Lado Direito Aprovado!";
                        m_state = Test_FTCommunicationVerify_AudioOutTest::State::SendToOKBuffer;
                    }
                    else
                    {
                        qDebug() << "Teste de Saída De Áudio Lado Direito Reprovado!";
                        m_state = Test_FTCommunicationVerify_AudioOutTest::State::SendToNOKBuffer;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::SendToOKBuffer:
        {
            switch(m_channel_state)
            {
                case Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Left_Channel:
                {
                    m_channel_state = Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Right_Channel;
                    m_state = Test_FTCommunicationVerify_AudioOutTest::State::SendInfoToVCU;
                }
                break;

                case Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Right_Channel:
                {
                    m_channel_state = Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Left_Channel;
                    m_state = Test_FTCommunicationVerify_AudioOutTest::State::End;
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::SendToNOKBuffer:
        {
            switch(m_channel_state)
            {
                case Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Left_Channel:
                {
                    m_channel_state = Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Right_Channel;
                    m_state = Test_FTCommunicationVerify_AudioOutTest::State::SendInfoToVCU;
                }
                break;

                case Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Right_Channel:
                {
                    m_channel_state = Test_FTCommunicationVerify_AudioOutTest::ChannelStateEnum::Left_Channel;
                    m_state = Test_FTCommunicationVerify_AudioOutTest::State::End;
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::End:
        {
            emit Signal_FTCommunicationVerify_AudioOutTest_End();
            return true;
            m_state = Test_FTCommunicationVerify_AudioOutTest::State::Idle;
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::Canceled:
        {
            m_state = Test_FTCommunicationVerify_AudioOutTest::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTCommunicationVerify_AudioOutTest::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTCommunicationVerify_AudioOutTest::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTCommunicationVerify_AudioOutTest::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_AudioOutTest* device = static_cast<Test_FTCommunicationVerify_AudioOutTest*>(instance);
    device->RxPackets.append(packet);
}

Test_FTCommunicationVerify_AudioOutTest::VCUtestResponse Test_FTCommunicationVerify_AudioOutTest::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;

    if (!m_request->haveError)
    {
            if (m_ID.FromStream(m_request->Response.Payload))
            {
                _VCUtestResponse.result = m_request->Response.Payload[0];
            }
    }
    return _VCUtestResponse;
}

void Test_FTCommunicationVerify_AudioOutTest::slot_CancelButtonClicked()
{
    m_state = Test_FTCommunicationVerify_AudioOutTest::State::Canceled;
}


