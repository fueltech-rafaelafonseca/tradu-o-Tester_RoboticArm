#include "Test_FTIhmVerify.h"

Test_FTIhmVerify::Test_FTIhmVerify(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                   FT_Prot_V2_Comm* protocolECU,
                                   Process_Controller* processCtrl,
                                   FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                   FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                   QVector<TestResult *> &testResultList,
                                   TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTIhmVerify::State::Start),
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

bool Test_FTIhmVerify::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTIhmVerify::State::Start:
        {
            emit Signal_FTIhmVerify_TouchVerify_Start();
            m_state = Test_FTIhmVerify::State::ProtocolConfiguration;
        }
        break;

        case Test_FTIhmVerify::State::ProtocolConfiguration:
        {
            m_protocolECU->ChangeDestiny(m_ProtDataECU, IDevice::ECU_Interface);
            m_configFinished = true;

            if(m_configFinished == true)
            {
                m_state = Test_FTIhmVerify::State::SendInfoToVCU;
            }
        }
        break;

        case Test_FTIhmVerify::State::SendInfoToVCU:
        {
            m_ECUConfig.info = StartTest;
            m_protocolECU->Test_RequestInterfaceTest(m_ProtDataECU, m_ECUConfig.info, &m_request);
            m_state = Test_FTIhmVerify::State::WaitVCU;
        }
        break;

        case Test_FTIhmVerify::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTIhmVerify::State::TestValidation;
                }
            }
        }
        break;

        case Test_FTIhmVerify::State::TestValidation:
        {
            m_VCUtestResponse = readReponse(&m_request);
            if(m_VCUtestResponse.result == 0x1)
            {
                qDebug() << "Teste de Interface Aprovado!";
                m_state = Test_FTIhmVerify::State::SendToOKBuffer;
            }
            else
            {
                qDebug() << "Teste de Interface Reprovado!";
                m_state = Test_FTIhmVerify::State::SendToNOKBuffer;
            }
        }
        break;

        case Test_FTIhmVerify::State::SendToOKBuffer:
        {
            m_state = Test_FTIhmVerify::State::End;
        }
        break;

        case Test_FTIhmVerify::State::SendToNOKBuffer:
        {
            m_state = Test_FTIhmVerify::State::End;
        }
        break;

        case Test_FTIhmVerify::State::End:
        {
            emit Signal_FTIhmVerify_TouchVerify_End();
            return true;
            m_state = Test_FTIhmVerify::State::Idle;
        }
        break;

        case Test_FTIhmVerify::State::Canceled:
        {
            m_state = Test_FTIhmVerify::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTIhmVerify::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTIhmVerify::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTIhmVerify::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTIhmVerify* device = static_cast<Test_FTIhmVerify*>(instance);
    device->RxPackets.append(packet);
}

Test_FTIhmVerify::VCUtestResponse Test_FTIhmVerify::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;

    if (!m_request->haveError)
    {
            if (m_ID.FromStream(m_request->Response.Payload))
            {
//                qDebug() << "Resposta Recebida";

                _VCUtestResponse.result = m_request->Response.Payload[0];

//                qDebug() << "Tipo de Teste"<< _VCUtestResponse.testType;
//                qDebug() << "Tipo do Sinal" << _VCUtestResponse.signalType;
//                qDebug() << "Resultado" << _VCUtestResponse.result;
            }
    }
    return _VCUtestResponse;
}

void Test_FTIhmVerify::slot_CancelButtonClicked()
{
    m_state = Test_FTIhmVerify::State::Canceled;
}


