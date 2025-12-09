#include "Test_FTCommunicationVerify_MemoryVerify.h"

Test_FTCommunicationVerify_MemoryVerify::Test_FTCommunicationVerify_MemoryVerify(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                 FT_Prot_V2_Comm* protocolECU,
                                                                                 Process_Controller* processCtrl,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                 QVector<TestResult *> &testResultList,
                                                                                 TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTCommunicationVerify_MemoryVerify::State::Start),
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
}

bool Test_FTCommunicationVerify_MemoryVerify::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_MemoryVerify::State::Start:
        {
            emit Signal_FTCommunicationVerify_eMMCMemoryVerify_Start();
        }
        break;

        case Test_FTCommunicationVerify_MemoryVerify::State::ProtocolConfiguration:
        {
            m_protocolECU->ChangeDestiny(m_ProtDataECU, IDevice::ECU_Interface);
            m_configFinished = true;

            if(m_configFinished == true)
            {
                m_state = Test_FTCommunicationVerify_MemoryVerify::State::SendInfoToVCU;
            }
        }
        break;

        case Test_FTCommunicationVerify_MemoryVerify::State::SendInfoToVCU:
        {
            m_ECUConfig.info = StartTest;
            m_protocolECU->Test_RequestMemoryTest(m_ProtDataECU, m_ECUConfig.info, &m_request);
            m_state = Test_FTCommunicationVerify_MemoryVerify::State::WaitVCU;
        }
        break;

        case Test_FTCommunicationVerify_MemoryVerify::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTCommunicationVerify_MemoryVerify::State::TestValidation;
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_MemoryVerify::State::TestValidation:
        {
            m_VCUtestResponse = readReponse(&m_request);
            if(m_VCUtestResponse.result == 0x1)
            {
                qDebug() << "Teste de Memórias Aprovado!";
                m_state = Test_FTCommunicationVerify_MemoryVerify::State::SendToOKBuffer;
            }
            else
            {
                qDebug() << "Teste de Memórias Reprovado!";
                m_state = Test_FTCommunicationVerify_MemoryVerify::State::SendToNOKBuffer;
            }
        }
        break;
            
        case Test_FTCommunicationVerify_MemoryVerify::State::SendToOKBuffer:
        {
            m_state = Test_FTCommunicationVerify_MemoryVerify::State::End;
        }
        break;
            
        case Test_FTCommunicationVerify_MemoryVerify::State::SendToNOKBuffer:
        {
            m_state = Test_FTCommunicationVerify_MemoryVerify::State::End;
        }
        break;
                        
        case Test_FTCommunicationVerify_MemoryVerify::State::End:
        {
            emit Signal_FTCommunicationVerify_eMMCMemoryVerify_End();
            return true;
            m_state = Test_FTCommunicationVerify_MemoryVerify::State::Idle;
        }
        break;
            
        case Test_FTCommunicationVerify_MemoryVerify::State::Canceled:
        {
            m_state = Test_FTCommunicationVerify_MemoryVerify::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTCommunicationVerify_MemoryVerify::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTCommunicationVerify_MemoryVerify::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTCommunicationVerify_MemoryVerify::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_MemoryVerify* device = static_cast<Test_FTCommunicationVerify_MemoryVerify*>(instance);
    device->RxPackets.append(packet);
}

Test_FTCommunicationVerify_MemoryVerify::VCUtestResponse Test_FTCommunicationVerify_MemoryVerify::readReponse(FT_Prot_V2_Requests *m_request)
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

void Test_FTCommunicationVerify_MemoryVerify::slot_CancelButtonClicked()
{
    m_state = Test_FTCommunicationVerify_MemoryVerify::State::Canceled;
}
