#include "Test_FTCommunicationVerify_AudioInTest.h"

Test_FTCommunicationVerify_AudioInTest::Test_FTCommunicationVerify_AudioInTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                               FT_Prot_V2_Comm* protocolECU,
                                                                               Process_Controller* processCtrl,
                                                                               FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                               FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                               QVector<TestResult*>& testResultList,
                                                                               TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTCommunicationVerify_AudioInTest::State::Start),
    m_channel_state(Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel),
    m_frequency_state(Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::LowFrequency),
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

bool Test_FTCommunicationVerify_AudioInTest::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_AudioInTest::State::Start:
        {
            emit Signal_FTCommunicationVerify_MicTest_Start();
            m_state = Test_FTCommunicationVerify_AudioInTest::State::ProtocolConfiguration;
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::ProtocolConfiguration:
        {
//            m_protocolECU->ChangeDestiny(m_ProtDataECU, IDevice::ECU_Interface);
            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Communication_Control);
            }
            m_testResult.group = groupName;
            m_testResult.name = name;
            m_testResult.lote = lote;
            m_testResult.serie = serie;
            m_configFinished = true;

            if(m_configFinished == true)
            {
                m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel:
        {
            switch(m_frequency_state)
            {
                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::LowFrequency:
                {
                    m_TesterConfig.frequency = Low;
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_TesterConfig.channel = Left;
                            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                            {
                                protocolTester->Tester_FTAudioInTest(m_ProtDataTester, m_TesterConfig.frequency, m_TesterConfig.channel, &m_request);
                            }
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::WaitTester;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_TesterConfig.channel = Right;
                            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                            {
                                protocolTester->Tester_FTAudioInTest(m_ProtDataTester, m_TesterConfig.frequency, m_TesterConfig.channel, &m_request);
                            }
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::WaitTester;
                        }
                        break;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::MediumFrequency:
                {
                    m_TesterConfig.frequency = Medium;
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_TesterConfig.channel = Left;
                            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                            {
                                protocolTester->Tester_FTAudioInTest(m_ProtDataTester, m_TesterConfig.frequency, m_TesterConfig.channel, &m_request);
                            }
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::WaitTester;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_TesterConfig.channel = Right;
                            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                            {
                                protocolTester->Tester_FTAudioInTest(m_ProtDataTester, m_TesterConfig.frequency, m_TesterConfig.channel, &m_request);
                            }
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::WaitTester;
                        }
                        break;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::HighFrequency:
                {
                    m_TesterConfig.frequency = High;
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_TesterConfig.channel = Left;
                            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                            {
                                protocolTester->Tester_FTAudioInTest(m_ProtDataTester, m_TesterConfig.frequency, m_TesterConfig.channel, &m_request);
                            }
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::WaitTester;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_TesterConfig.channel = Right;
                            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                            {
                                protocolTester->Tester_FTAudioInTest(m_ProtDataTester, m_TesterConfig.frequency, m_TesterConfig.channel, &m_request);
                            }
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::WaitTester;
                        }
                        break;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::WaitTester:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTCommunicationVerify_AudioInTest::State::SendInfoToVCU;
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::SendInfoToVCU:
        {
            switch(m_channel_state)
            {
                case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                {
                    m_ECUConfig.channel = Left;
                    m_protocolECU->Test_RequestAudioInTest(m_ProtDataTester, m_ECUConfig.channel, &m_request);
                    m_state = Test_FTCommunicationVerify_AudioInTest::State::WaitVCU;
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                {
                    m_ECUConfig.channel = Right;
                    m_protocolECU->Test_RequestAudioInTest(m_ProtDataTester, m_ECUConfig.channel, &m_request);
                    m_state = Test_FTCommunicationVerify_AudioInTest::State::WaitVCU;
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTCommunicationVerify_AudioInTest::State::ResultValidation;
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::ResultValidation:
        {
            m_VCUtestResponse = readReponse(&m_request);
            switch(m_frequency_state)
            {
                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::LowFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            if(m_VCUtestResponse.result == 0x1)
                            {
                                qDebug() << "Teste de Entrada De Áudio em Baixa Frequência Lado Esquerdo Aprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToOKBuffer;
                            }
                            else
                            {
                                qDebug() << "Teste de Entrada De Áudio em Baixa Frequência Lado Esquerdo Reprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToNOKBuffer;
                            }
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            if(m_VCUtestResponse.result == 0x1)
                            {
                                qDebug() << "Teste de Entrada De Áudio em Baixa Frequência Lado Direito Aprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToOKBuffer;
                            }
                            else
                            {
                                qDebug() << "Teste de Entrada De Áudio em Baixa Frequência Lado Direito Reprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToNOKBuffer;
                            }
                        }
                        break;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::MediumFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            if(m_VCUtestResponse.result == 0x1)
                            {
                                qDebug() << "Teste de Entrada De Áudio em Média Frequência Lado Esquerdo Aprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToOKBuffer;
                            }
                            else
                            {
                                qDebug() << "Teste de Entrada De Áudio em Média Frequência Lado Esquerdo Reprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToNOKBuffer;
                            }
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            if(m_VCUtestResponse.result == 0x1)
                            {
                                qDebug() << "Teste de Entrada De Áudio em Média Frequência Lado Direito Aprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToOKBuffer;
                            }
                            else
                            {
                                qDebug() << "Teste de Entrada De Áudio em Média Frequência Lado Direito Reprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToNOKBuffer;
                            }
                        }
                        break;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::HighFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            if(m_VCUtestResponse.result == 0x1)
                            {
                                qDebug() << "Teste de Entrada De Áudio em Alta Frequência Lado Esquerdo Aprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToOKBuffer;
                            }
                            else
                            {
                                qDebug() << "Teste de Entrada De Áudio em Alta Frequência Lado Esquerdo Reprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToNOKBuffer;
                            }
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            if(m_VCUtestResponse.result == 0x1)
                            {
                                qDebug() << "Teste de Entrada De Áudio em Alta Frequência Lado Direito Aprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToOKBuffer;
                            }
                            else
                            {
                                qDebug() << "Teste de Entrada De Áudio em Alta Frequência Lado Direito Reprovado!";
                                m_state = Test_FTCommunicationVerify_AudioInTest::State::SendToNOKBuffer;
                            }
                        }
                        break;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::SendToOKBuffer:
        {
            switch(m_frequency_state)
            {
                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::LowFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel;
                            m_frequency_state = Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::MediumFrequency;
                        }
                        break;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::MediumFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel;
                            m_frequency_state = Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::HighFrequency;
                        }
                        break;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::HighFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::End;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel;
                            m_frequency_state = Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::LowFrequency;
                        }
                        break;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::SendToNOKBuffer:
        {
            switch(m_frequency_state)
            {
                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::LowFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel;
                            m_frequency_state = Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::MediumFrequency;
                        }
                        break;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::MediumFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel;
                            m_frequency_state = Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::HighFrequency;
                        }
                        break;
                    }
                }
                break;

                case Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::HighFrequency:
                {
                    switch(m_channel_state)
                    {
                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::SetTesterChannel;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel;
                        }
                        break;

                        case Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Right_Channel:
                        {
                            m_state = Test_FTCommunicationVerify_AudioInTest::State::End;
                            m_channel_state = Test_FTCommunicationVerify_AudioInTest::ChannelStateEnum::Left_Channel;
                            m_frequency_state = Test_FTCommunicationVerify_AudioInTest::FrequecyStateEnum::LowFrequency;
                        }
                        break;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::End:
        {
            emit Signal_FTCommunicationVerify_MicTest_End();
            return true;
            m_state = Test_FTCommunicationVerify_AudioInTest::State::Idle;
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::Canceled:
        {
            m_state = Test_FTCommunicationVerify_AudioInTest::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTCommunicationVerify_AudioInTest::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTCommunicationVerify_AudioInTest::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTCommunicationVerify_AudioInTest::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_AudioInTest* device = static_cast<Test_FTCommunicationVerify_AudioInTest*>(instance);
    device->RxPackets.append(packet);
}

Test_FTCommunicationVerify_AudioInTest::VCUtestResponse Test_FTCommunicationVerify_AudioInTest::readReponse(FT_Prot_V2_Requests *m_request)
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

void Test_FTCommunicationVerify_AudioInTest::slot_CancelButtonClicked()
{
    m_state = Test_FTCommunicationVerify_AudioInTest::State::Canceled;
}
