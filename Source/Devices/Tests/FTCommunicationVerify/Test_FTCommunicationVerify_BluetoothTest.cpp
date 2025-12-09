#include "Test_FTCommunicationVerify_BluetoothTest.h"

Test_FTCommunicationVerify_BluetoothTest::Test_FTCommunicationVerify_BluetoothTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                   FT_Prot_V2_Comm* protocolECU,
                                                                                   Process_Controller* processCtrl,
                                                                                   FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                   FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                   QVector<TestResult*>& testResultList,
                                                                                   TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTCommunicationVerify_BluetoothTest::State::Start),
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

bool Test_FTCommunicationVerify_BluetoothTest::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_BluetoothTest::State::Start:
        {
            emit Signal_FTCommunicationVerify_BluetoothTest_Start();
            m_state = Test_FTCommunicationVerify_BluetoothTest::State::ProtocolConfiguration;
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::ProtocolConfiguration:
        {
            m_protocolECU->ChangeDestiny(m_ProtDataECU, IDevice::ECU_Interface);
            m_configFinished = true;

            if(m_configFinished == true)
            {
                m_state = Test_FTCommunicationVerify_BluetoothTest::State::SendInfoToVCU;
            }
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::SendInfoToVCU:
        {
            m_ECUConfig.info = StartTest;
            m_protocolECU->Test_RequestBluetoothTest(m_ProtDataECU, m_ECUConfig.info, &m_request);
            m_state = Test_FTCommunicationVerify_BluetoothTest::State::WaitVCU;
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTCommunicationVerify_BluetoothTest::State::ConnectionValidation;
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::ConnectionValidation:
        {
            m_VCUtestResponse = readReponse(&m_request);
            if(m_VCUtestResponse.result == 0x1)
            {
                qDebug() << "Teste de Interface Aprovado!";
                m_state = Test_FTCommunicationVerify_BluetoothTest::State::SendToOKBuffer;
            }
            else
            {
                qDebug() << "Teste de Interface Reprovado!";
                m_state = Test_FTCommunicationVerify_BluetoothTest::State::SendToNOKBuffer;
            }
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::SendToOKBuffer:
        {
            m_state = Test_FTCommunicationVerify_BluetoothTest::State::End;
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::SendToNOKBuffer:
        {
            m_state = Test_FTCommunicationVerify_BluetoothTest::State::End;
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::End:
        {
            emit Signal_FTCommunicationVerify_BluetoothTest_End();
            m_state = Test_FTCommunicationVerify_BluetoothTest::State::Idle;
            return true;
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::Canceled:
        {
            m_state = Test_FTCommunicationVerify_BluetoothTest::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTCommunicationVerify_BluetoothTest::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTCommunicationVerify_BluetoothTest::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTCommunicationVerify_BluetoothTest::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_BluetoothTest* device = static_cast<Test_FTCommunicationVerify_BluetoothTest*>(instance);
    device->RxPackets.append(packet);
}

Test_FTCommunicationVerify_BluetoothTest::VCUtestResponse Test_FTCommunicationVerify_BluetoothTest::readReponse(FT_Prot_V2_Requests *m_request)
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

void Test_FTCommunicationVerify_BluetoothTest::slot_CancelButtonClicked()
{
    m_state = Test_FTCommunicationVerify_BluetoothTest::State::Canceled;
}


