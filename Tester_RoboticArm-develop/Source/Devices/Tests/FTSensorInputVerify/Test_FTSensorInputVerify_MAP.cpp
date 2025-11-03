#include "Test_FTSensorInputVerify_MAP.h"

Test_FTSensorInputVerify_MAP::Test_FTSensorInputVerify_MAP(QVector<FT_Prot_V2_Comm *> protocolTesterVec,
                                                           FT_Prot_V2_Comm* protocolECU,
                                                           Process_Controller* processCtrl,
                                                           FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester,
                                                           FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU,
                                                           QVector<TestResult*>& testResultList,
                                                           TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTSensorInputVerify_MAP::State::Start),
    m_pressureState(Test_FTSensorInputVerify_MAP::PressureState::Positive),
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

    testPass = true;

    m_configFinished = false;

    m_VCUtestResponse.resize(2);

    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(2);
    m_testResult.description.resize(2);
}

bool Test_FTSensorInputVerify_MAP::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTSensorInputVerify_MAP::State::Start:
        {
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            m_pressureState = Test_FTSensorInputVerify_MAP::PressureState::Positive;
            m_state = Test_FTSensorInputVerify_MAP::State::ProtocolConfiguration;
            m_secondProgressBarValue = 0;
            emit Signal_FTSensorInputVerify_MAP_Start();
            emit sendMessageToTextBox("Iniciou o Teste de MAP");
            emit setSecondProgressBarValue(m_secondProgressBarValue);
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::ProtocolConfiguration:
        {
            if(peripheral == "map")
            {
                m_ECUConfig.peripheral = MAP;
            }

            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_testResult.group = groupName;
                    m_testResult.name = name;
                    m_testResult.lote = lote;
                    m_testResult.serie = serie;
                    m_testResult.testerId = testerId;
                    m_configFinished = true;
                }
                else
                {
                    m_state = Test_FTSensorInputVerify_MAP::State::Start;
                }
            }

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTSensorInputVerify_MAP::State::SetPressure;
            }
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::SetPressure:
        {
            switch(m_pressureState)
            {
                case Test_FTSensorInputVerify_MAP::PressureState::Positive:
                {
                    m_testerConfig.testType = PositivePressure;
                    emit sendMessageToTextBox("Solicitando Leitura de Pressão Positiva");
                    foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                    {
                        protocolTester->Tester_FTMapTestConfig(m_ProtDataTester, m_testerConfig.testType, &m_request);
                    }
                    m_state = Test_FTSensorInputVerify_MAP::State::WaitPressure;
                }
                break;

                case Test_FTSensorInputVerify_MAP::PressureState::Negative:
                {
                    m_testerConfig.testType = NegativePressure;
                    emit sendMessageToTextBox("Solicitando Leitura de Pressão Negativa");
                    foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                    {
                        protocolTester->Tester_FTMapTestConfig(m_ProtDataTester, m_testerConfig.testType, &m_request);
                    }
                    m_state = Test_FTSensorInputVerify_MAP::State::WaitPressure;
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::WaitPressure:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {

                    m_state = Test_FTSensorInputVerify_MAP::State::SendInfoToVCU;
//                    m_state = Test_FTSensorInputVerify_MAP::State::TurnOFFPumpTest;
                }
                else
                {
                    m_state = Test_FTSensorInputVerify_MAP::State::SetPressure;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::SendInfoToVCU:
        {
//            if(m_request.isFinished)
//            {
//                if(!m_request.haveError)
//                {
//                    qDebug() << "Desligou a bomba";
//                    m_state = Test_FTSensorInputVerify_MAP::State::SetPressure;
//                }
//                else
//                {
//                    m_state = Test_FTSensorInputVerify_MAP::State::TurnOFFPumpTest;
//                }
//            }
            m_protocolECU->Test_RequestMAPSensorTest(m_ProtDataECU, &m_request);
            m_state = Test_FTSensorInputVerify_MAP::State::WaitVCU;
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_MAP::State::PressureValidation;
                }
                else
                {
                    m_state = Test_FTSensorInputVerify_MAP::State::SendInfoToVCU;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::PressureValidation:
        {
            switch(m_pressureState)
            {
                case Test_FTSensorInputVerify_MAP::PressureState::Positive:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_MAP::PressureState::Positive] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_MAP::PressureState::Positive].readValue < uperPositivePressure && m_VCUtestResponse[Test_FTSensorInputVerify_MAP::PressureState::Positive].readValue > lowerPositivePressure)
                    {
                        qDebug() << "Pressão Positiva lida Corretamente";
                    }
                    else
                    {
                        qDebug() << "Pressão Positiva lida Errado";
                        m_testResult.description[Test_FTSensorInputVerify_MAP::PressureState::Positive] = "Pressão Positiva Lida Errada. Esperado 0.5 bar"
                                                                                                          "Valor de Pressão Lido: "+QString::number(m_VCUtestResponse[Test_FTSensorInputVerify_MAP::PressureState::Positive].readValue);
                        m_errorCounter++;
                    }
//                    m_pressureState = Test_FTSensorInputVerify_MAP::PressureState::Negative;
                    m_state = Test_FTSensorInputVerify_MAP::State::TurnOFFPump;
                }
                break;

                case Test_FTSensorInputVerify_MAP::PressureState::Negative:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_MAP::PressureState::Negative] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_MAP::PressureState::Negative].readValue < uperNegativePressure && m_VCUtestResponse[Test_FTSensorInputVerify_MAP::PressureState::Negative].readValue > lowerNegativePressure)
                    {
                        qDebug() << "Pressão Negativa lida Corretamente";
                    }
                    else
                    {
                        qDebug() << "Pressão Negativa lida Errado";
                        m_testResult.description[Test_FTSensorInputVerify_MAP::PressureState::Positive] = "Pressão Negativa Lida Errada. Esperado -0.5 bar"
                                                                                                          "Valor de Pressão Lido: "+QString::number(m_VCUtestResponse[Test_FTSensorInputVerify_MAP::PressureState::Negative].readValue);
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_MAP::State::TurnOFFPump;
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::TurnOFFPump:
        {
            m_testerConfig.testType = TurnOFF;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTMapTestConfig(m_ProtDataTester, m_testerConfig.testType, &m_request);
            }
            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTSensorInputVerify_MAP::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {
                m_state = Test_FTSensorInputVerify_MAP::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_pressureState] = TestResult::Pass;
                m_secondProgressBarValue = ((static_cast<float>(m_pressureState+1)/static_cast<float>(2))*100);
                emit setSecondProgressBarValue(m_secondProgressBarValue);
                if(m_pressureState == Test_FTSensorInputVerify_MAP::PressureState::Positive)
                {
                    m_state = Test_FTSensorInputVerify_MAP::State::SetPressure;
                    m_pressureState = Test_FTSensorInputVerify_MAP::PressureState::Negative;
                }
                else
                {
                    m_state = Test_FTSensorInputVerify_MAP::State::End;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_pressureState] = TestResult::Fail;
                m_secondProgressBarValue = ((static_cast<float>(m_pressureState+1)/static_cast<float>(2))*100);
                emit setSecondProgressBarValue(m_secondProgressBarValue);
                if(m_pressureState == Test_FTSensorInputVerify_MAP::PressureState::Positive)
                {
                    m_state = Test_FTSensorInputVerify_MAP::State::SetPressure;
                    m_pressureState = Test_FTSensorInputVerify_MAP::PressureState::Negative;
                }
                else
                {
                    m_state = Test_FTSensorInputVerify_MAP::State::End;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::End:
        {
            if(testPass)
            {
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de MAP APROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            else
            {
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de MAP REPROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            m_TestResultController->sendResultToDatabase(&m_testResult);

            m_testResultList.append(&m_testResult);
            emit Signal_FTSensorInputVerify_MAP_End();
            m_state = Test_FTSensorInputVerify_MAP::State::Idle;
            return true;
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::Canceled:
        {
            m_state = Test_FTSensorInputVerify_MAP::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::Idle:
        {      
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
             m_state = Test_FTSensorInputVerify_MAP::State::Start;
        }
        break;

        case Test_FTSensorInputVerify_MAP::State::TurnOFFPumpTest:
        {
//            m_testerConfig.testType = TurnOFF;
//            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
//            {
//                protocolTester->Tester_FTMapTestConfig(m_ProtDataTester, m_testerConfig.testType, &m_request);
//            }
//            m_pressureState = Test_FTSensorInputVerify_MAP::PressureState::Negative;
//            m_state = Test_FTSensorInputVerify_MAP::State::SendInfoToVCU;
        }
        break;
    }
    return false;
}

void Test_FTSensorInputVerify_MAP::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTSensorInputVerify_MAP* device = static_cast<Test_FTSensorInputVerify_MAP*>(instance);
    device->RxPackets.append(packet);
}

Test_FTSensorInputVerify_MAP::VCUTestResponse Test_FTSensorInputVerify_MAP::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUTestResponse _VCUtestResponse;

    int _firstOffset = 0;

    if (!m_request->haveError)
    {
            if (m_ID.FromStream(m_request->Response.Payload))
            {
//                qDebug() << "Resposta Recebida";

                _VCUtestResponse.readValue = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _firstOffset);
                _VCUtestResponse.result = m_request->Response.Payload[4];

//                qDebug() << "Tipo do Sinal" << _VCUtestResponse.readValue;
//                qDebug() << "Resultado" << _VCUtestResponse.result;
            }
    }
    return _VCUtestResponse;
}

void Test_FTSensorInputVerify_MAP::slot_CancelButtonClicked()
{
    m_state = Test_FTSensorInputVerify_MAP::State::Canceled;
}
