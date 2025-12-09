#include "Test_FTSensorInputVerify_GearController.h"

Test_FTSensorInputVerify_GearController::Test_FTSensorInputVerify_GearController(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                 FT_Prot_V2_Comm* protocolECU,
                                                                                 Process_Controller* processCtrl,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                 QVector<TestResult*>& testResultList,
                                                                                 TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTSensorInputVerify_GearController::State::Start),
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
    //CONFIGURAÇÃO DA PLACA D
    m_testerConfig.pullDown = Disconnected;

    m_configFinished = false;

    testState = NotTested;
    boardType = Placa_A;

    testPass = false;

    m_VCUtestResponse.resize(3);
}

bool Test_FTSensorInputVerify_GearController::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTSensorInputVerify_GearController::State::Start:
        {
            emit Signal_FTSensorInputVerify_GearController_Start();
            m_state = Test_FTSensorInputVerify_GearController::ProtocolConfiguration;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::ProtocolConfiguration:
        {
            if(testType == "gear")
            {
                m_ECUConfig.testType = Gear;
                m_configFinished = true;
            }

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTSensorInputVerify_GearController::State::SetTesterNoGain;
            }
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::SetTesterNoGain:
        {
            m_testerConfig.pullDown = Connected;
            m_testerConfig.dcLevel = DC_2V5;
            m_test_state = Test_FTSensorInputVerify_GearController::Test_State::NoGain;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTGearTestConfig(m_ProtDataTester, m_testerConfig.pullDown, m_testerConfig.dcLevel, &m_request);
            }
            m_state = Test_FTSensorInputVerify_GearController::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::SetTesterPositiveGain:
        {
            m_testerConfig.pullDown = Connected;
            m_testerConfig.dcLevel = DC_Positive;
            m_test_state = Test_FTSensorInputVerify_GearController::Test_State::PositiveGain;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTGearTestConfig(m_ProtDataTester, m_testerConfig.pullDown, m_testerConfig.dcLevel, &m_request);
            }
            m_state = Test_FTSensorInputVerify_GearController::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::SetTesterNegativeGain:
        {
            m_testerConfig.pullDown = Connected;
            m_testerConfig.dcLevel = DC_Negative;
            m_test_state = Test_FTSensorInputVerify_GearController::Test_State::NegativeGain;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTGearTestConfig(m_ProtDataTester, m_testerConfig.pullDown, m_testerConfig.dcLevel, &m_request);
            }
            m_state = Test_FTSensorInputVerify_GearController::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::WaitTester:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    qDebug() << "Testador Respondeu.";
                    m_state = Test_FTSensorInputVerify_GearController::State::SetTesterNoGain;
                }
            }
        }

        case Test_FTSensorInputVerify_GearController::State::SendInfoToVCU:
        {
            m_protocolECU->Test_GearInputTest(m_ProtDataECU, m_ECUConfig.testType, &m_request);
            m_state = Test_FTSensorInputVerify_GearController::State::WaitVCU;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::WaitVCU:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_GearController::State::TestValidation;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::TestValidation:
        {
            switch(m_test_state)
            {
                case Test_FTSensorInputVerify_GearController::Test_State::NoGain:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::NoGain] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::NoGain].result == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::NoGain].testType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::NoGain].testType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_GearController::State::SetTesterPositiveGain;
                }
                break;

                case Test_FTSensorInputVerify_GearController::Test_State::PositiveGain:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::PositiveGain] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::PositiveGain].result == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::PositiveGain].testType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::PositiveGain].testType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_GearController::State::SetTesterNegativeGain;
                }
                break;

                case Test_FTSensorInputVerify_GearController::Test_State::NegativeGain:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::NegativeGain] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::NegativeGain].result == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::NegativeGain].testType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_GearController::Test_State::NegativeGain].testType<<" errado";
                        m_errorCounter++;
                    }
                    if(m_errorCounter > 0)
                    {
                        m_errorCounter = 0;
                        m_state = Test_FTSensorInputVerify_GearController::State::SendToNOKBuffer;
                        testPass = false;
                    }
                    else
                    {
                        m_errorCounter = 0;
                        m_state = Test_FTSensorInputVerify_GearController::State::SendToOKBuffer;
                        testPass = true;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::SendToOKBuffer:
        {
            m_state = Test_FTSensorInputVerify_GearController::State::End;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::SendToNOKBuffer:
        {
            m_state = Test_FTSensorInputVerify_GearController::State::End;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::End:
        {
            emit Signal_FTSensorInputVerify_GearController_End();
            m_state = Test_FTSensorInputVerify_GearController::State::Idle;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::Canceled:
        {
            m_state = Test_FTSensorInputVerify_GearController::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTSensorInputVerify_GearController::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTSensorInputVerify_GearController::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTSensorInputVerify_GearController::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTSensorInputVerify_GearController* device = static_cast<Test_FTSensorInputVerify_GearController*>(instance);
    device->RxPackets.append(packet);
}

Test_FTSensorInputVerify_GearController::VCUtestResponse Test_FTSensorInputVerify_GearController::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;

    int _firstOffset = 0;
    int _secondOffset = 2;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            qDebug() << "Resposta Recebida";

            _VCUtestResponse.testType = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _firstOffset);
            _VCUtestResponse.voltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _secondOffset);
            _VCUtestResponse.result = m_request->Response.Payload[6];

            qDebug() << "Tipo de Teste"<< _VCUtestResponse.testType;
            qDebug() << "Tipo do Sinal" << _VCUtestResponse.voltage;
            qDebug() << "Resultado" << _VCUtestResponse.result;
        }
    }
    return _VCUtestResponse;
}

void Test_FTSensorInputVerify_GearController::slot_CancelButtonClicked()
{
    m_state = Test_FTSensorInputVerify_GearController::State::Canceled;
}
