#include "Test_FTCommunicationVerify_CanCommunication.h"

Test_FTCommunicationVerify_CanCommunication::Test_FTCommunicationVerify_CanCommunication(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                         FT_Prot_V2_Comm* protocolECU,
                                                                                         Process_Controller* processCtrl,
                                                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                         QVector<TestResult*>& testResultList,
                                                                                         TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTCommunicationVerify_CanCommunication::State::Start),
    m_communication_state(Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead),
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
    boardType = Placa_A;

    testPass = false;

    m_configFinished = false;

    m_Channel = 1;
    m_ChannelECU = 1;
}

bool Test_FTCommunicationVerify_CanCommunication::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_CanCommunication::State::Start:
        {
            emit Signal_FTCommunicationVerify_CanCommunication_Start();
            m_state = Test_FTCommunicationVerify_CanCommunication::State::ProtocolConfiguration;
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::ProtocolConfiguration:
        {
            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Communication_Control);
            }
            m_configFinished = true;

            if(m_configFinished == true)
            {
                m_state = Test_FTCommunicationVerify_CanCommunication::State::SendInfoToTester;
            }
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::SendInfoToTester:
        {
            if(m_Channel <= numberOfChannels)
            {
                switch(m_communication_state)
                {
                    case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead:
                    {
                        m_TesterConfig.config = Write;
                        m_ECUConfig.config = Read;
                        m_TesterConfig.message = 0x1;
                        foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                        {
                            protocolTester->Tester_FTCanCommunicationTestConfig(m_ProtDataTester, m_TesterConfig.config, m_Channel, m_TesterConfig.message, &m_request);
                        }
                        m_state = Test_FTCommunicationVerify_CanCommunication::State::WaitTester;
                    }
                    break;

                    case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite:
                    {
                        foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                        {
                            protocolTester->Tester_FTCanCommunicationTestConfig(m_ProtDataTester, m_TesterConfig.config, m_Channel, m_TesterConfig.message, &m_request);
                        }
                        m_state = Test_FTCommunicationVerify_CanCommunication::State::WaitTester;
                    }
                    break;
                }
            }
            else
            {
                m_state = Test_FTCommunicationVerify_CanCommunication::State::End;
            }
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::WaitTester:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    switch(m_communication_state)
                    {
                        case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead:
                        {
                            m_state = Test_FTCommunicationVerify_CanCommunication::State::SendInfoToVCU;
                        }
                        break;

                        case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite:
                        {
                            m_state = Test_FTCommunicationVerify_CanCommunication::State::ResponseValidation;
                        }
                    break;
                    }
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::SendInfoToVCU:
        {
            switch(m_communication_state)
            {
                case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead:
                {
                    m_protocolECU->Tester_FTCanCommunicationTestConfig(m_ProtDataECU, m_TesterConfig.config, m_ChannelECU, m_TesterConfig.message, &m_request);
                    m_state = Test_FTCommunicationVerify_CanCommunication::State::WaitVCU;
                }
                break;

                case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite:
                {
                    m_TesterConfig.config = Read;
                    m_ECUConfig.config = Write;
                    m_ECUConfig.message = 0x1;
                    m_protocolECU->Tester_FTCanCommunicationTestConfig(m_ProtDataECU, m_TesterConfig.config, m_ChannelECU, m_TesterConfig.message, &m_request);
                    m_state = Test_FTCommunicationVerify_CanCommunication::State::WaitVCU;
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    switch(m_communication_state)
                    {
                    case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead:
                    {
                        m_state = Test_FTCommunicationVerify_CanCommunication::State::ResponseValidation;
                    }
                    break;

                    case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite:
                    {
                        m_state = Test_FTCommunicationVerify_CanCommunication::State::SendInfoToTester;
                    }
                    break;
                    }
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::ResponseValidation:
        {
            switch(m_communication_state)
            {
                case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead:
                {
                    m_CanResponse = readReponse(&m_request);
                    if(m_CanResponse.response == m_TesterConfig.message + 0x5)
                    {
                        qDebug() << "Teste de Leitura da Can Canal"<<m_ChannelECU<<"da VCU Aprovado!";
                        m_state = Test_FTCommunicationVerify_CanCommunication::State::SendToOKBuffer;
                    }
                    else
                    {
                        qDebug() << "Teste de Leitura da Can Canal"<<m_ChannelECU<<"da VCU Aprovado!";
                        m_state = Test_FTCommunicationVerify_CanCommunication::State::SendToNOKBuffer;
                    }
                }
                break;

                case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite:
                {
                    m_CanResponse = readReponse(&m_request);
                    if(m_CanResponse.response == m_ECUConfig.message + 0x5)
                    {
                        qDebug() << "Teste de Escrita da Can Canal"<<m_ChannelECU<<"da VCU Aprovado!";
                        m_state = Test_FTCommunicationVerify_CanCommunication::State::SendToOKBuffer;
                    }
                    else
                    {
                        qDebug() << "Teste de Escrita da Can Canal"<<m_ChannelECU<<"da VCU Aprovado!";
                        m_state = Test_FTCommunicationVerify_CanCommunication::State::SendToNOKBuffer;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::SendToOKBuffer:
        {
            switch(m_communication_state)
            {
                case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead:
                {
                    m_communication_state = Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite;
                    m_state = Test_FTCommunicationVerify_CanCommunication::State::SendInfoToVCU;
                }
                break;

                case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite:
                {
                    m_communication_state = Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead;
                    m_state = Test_FTCommunicationVerify_CanCommunication::State::SendInfoToTester;
                    m_Channel++;
                    m_ChannelECU++;
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::SendToNOKBuffer:
        {
            switch(m_communication_state)
            {
                case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead:
                {
                    m_communication_state = Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite;
                    m_state = Test_FTCommunicationVerify_CanCommunication::State::SendInfoToTester;
                }
                break;

                case Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterRead_VCUWrite:
                {
                    m_communication_state = Test_FTCommunicationVerify_CanCommunication::CommunicationState::TesterWrite_VCURead;
                    m_state = Test_FTCommunicationVerify_CanCommunication::State::SendInfoToTester;
                    m_Channel++;
                    m_ChannelECU++;
                }
                break;
            }
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::End:
        {
            emit Signal_FTCommunicationVerify_CanCommunication_End();
            return true;
            m_state = Test_FTCommunicationVerify_CanCommunication::State::Idle;
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::Canceled:
        {
            m_state = Test_FTCommunicationVerify_CanCommunication::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTCommunicationVerify_CanCommunication::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTCommunicationVerify_CanCommunication::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTCommunicationVerify_CanCommunication::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_CanCommunication* device = static_cast<Test_FTCommunicationVerify_CanCommunication*>(instance);
    device->RxPackets.append(packet);
}

Test_FTCommunicationVerify_CanCommunication::CanResponse Test_FTCommunicationVerify_CanCommunication::readReponse(FT_Prot_V2_Requests *m_request)
{
    CanResponse _CanResponse;

    if (!m_request->haveError)
    {
            if (m_ID.FromStream(m_request->Response.Payload))
            {
                _CanResponse.channel = m_request->Response.Payload[0];
                _CanResponse.response = m_request->Response.Payload[1];
            }
    }
    return _CanResponse;
}

void Test_FTCommunicationVerify_CanCommunication::slot_CancelButtonClicked()
{
    m_state = Test_FTCommunicationVerify_CanCommunication::State::Canceled;
}
