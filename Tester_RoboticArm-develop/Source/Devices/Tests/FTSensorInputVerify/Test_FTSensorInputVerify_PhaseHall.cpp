#include "Test_FTSensorInputVerify_PhaseHall.h"

Test_FTSensorInputVerify_PhaseHall::Test_FTSensorInputVerify_PhaseHall(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                       FT_Prot_V2_Comm* protocolECU,
                                                                       Process_Controller* processCtrl,
                                                                       FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                       FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                       QVector<TestResult*>& testResultList,
                                                                       TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTSensorInputVerify_PhaseHall::State::Start),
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
    m_VCUtestResponse.resize(4);

    testPass = true;

    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    m_configFinished = false;

    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(4);
    m_testResult.description.resize(4);
}

bool Test_FTSensorInputVerify_PhaseHall::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTSensorInputVerify_PhaseHall::State::Start:
        {
            qDebug() << "Iniciou Teste";
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            m_state = Test_FTSensorInputVerify_PhaseHall::State::ProtocolConfiguration;
            emit Signal_FTSensorInputVerify_PhaseHall_Start();
            emit sendMessageToTextBox("Iniciou o Teste de Fase com Sinal Hall");
            emit setSecondProgressBarValue(m_secondProgressBarValue);
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::ProtocolConfiguration:
        {
            if(testType == "Phase")
            {
                m_ECUConfig.testType = Phase;
            }
            else if(testType == "Phonic")
            {
                m_ECUConfig.testType = Phonic;
            }
            else if(testType == "VR")
            {
                m_ECUConfig.testType = VR;
            }

            if(signalType == "Hall")
            {
                m_ECUConfig.signalType = Hall;
            }
            else if(signalType == "Inductive Single")
            {
                m_ECUConfig.signalType = Indutive_Single;
            }
            else if(signalType == "Inductive Differential")
            {
                m_ECUConfig.signalType = Indutive_Differential;
            }

            if(phonic == "Hall")
            {
                m_testerConfig.phonic = Hall;
            }
            else if(phonic == "Inductive Single")
            {
                m_testerConfig.phonic = Indutive_Single;
            }
            else if(phonic == "Inductive Differential")
            {
                m_testerConfig.phonic = Indutive_Differential;
            }

            if(phase == "Hall")
            {
                m_testerConfig.phase = Hall;
            }
            else if(phase == "Inductive Single")
            {
                m_testerConfig.phase = Indutive_Single;
            }
            else if(phase == "Inductive Differential")
            {
                m_testerConfig.phase = Indutive_Differential;
            }
            else if(phase == "OFF")
            {
                m_testerConfig.phase = OFF;
            }

            if(dcLevel == "0")
            {
                m_testerConfig.dcLevel = DC_0V;
                m_ECUConfig.dcLevel = DC_0V;                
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
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::Start;
                }
            }
//            m_configFinished = true;


            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTSensorInputVerify_PhaseHall::State::SetTesterLowSpeedHighAmplitude;
            }
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::SetTesterLowSpeedHighAmplitude:
        {
            m_testerConfig.acLevel = AC_5V0;
            m_testerConfig.rpm = Extra_Low;
            m_test_state = Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude;
            qDebug() << "                                                     ";
            qDebug() << "*****************************************************";
            qDebug() << "Inicio do teste com baixo RPM com alta amplitude Hall";
            qDebug() << "*****************************************************";
            qDebug() << "                                                     ";
            emit sendMessageToTextBox("Solicitando Leitura da Fase Hall da VCU (baixo RPM com alta amplitude)");
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::SetTesterLowSpeedLowAmplitude:
        {
            m_testerConfig.acLevel = AC_1V0;
            m_testerConfig.rpm = Extra_Low;
            m_test_state = Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude;
            qDebug() << "                                                     ";
            qDebug() << "*****************************************************";
            qDebug() << "Inicio do teste com baixo RPM com baixa amplitude Hall";
            qDebug() << "*****************************************************";
            qDebug() << "                                                     ";
            emit sendMessageToTextBox("Solicitando Leitura do Fase Hall da VCU (baixo RPM com baixa amplitude)");
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::SetTesterHighSpeedHighAmplitude:
        {
            m_testerConfig.acLevel = AC_5V0;
            m_testerConfig.rpm = High;
            m_test_state = Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude;
            qDebug() << "                                                     ";
            qDebug() << "*****************************************************";
            qDebug() << "Inicio do teste com alto RPM com alta amplitude Hall";
            qDebug() << "*****************************************************";
            qDebug() << "                                                     ";
            emit sendMessageToTextBox("Solicitando Leitura do RPM Hall da VCU (alto RPM com alta amplitude)");
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::SetTesterHighSpeedLowAmplitude:
        {
            m_testerConfig.acLevel = AC_1V0;
            m_testerConfig.rpm = High;
            m_test_state = Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude;
            qDebug() << "                                                     ";
            qDebug() << "*****************************************************";
            qDebug() << "Inicio do teste com alto RPM com baixa amplitude Hall";
            qDebug() << "*****************************************************";
            qDebug() << "                                                     ";
            emit sendMessageToTextBox("Solicitando Leitura do RPM Hall da VCU (alto RPM com baixa amplitude)");
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::WaitTester:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
//                    m_state = Test_FTSensorInputVerify_PhaseHall::State::SetTesterLowSpeedHighAmplitude;
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::SendInfoToVCU;
                }
//                else
//                {
//                    m_state = Test_FTSensorInputVerify_PhaseHall::State::SetTesterLowSpeedHighAmplitude;
//                }
            }
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::SendInfoToVCU:
        {
            switch(m_test_state)
            {
                case Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude:
                {
                    m_ECUConfig.acLevel = 5;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude:
                {
                    m_ECUConfig.acLevel = 1;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude:
                {
                    m_ECUConfig.acLevel = 5;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude:
                {
                    m_ECUConfig.acLevel = 1;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitVCU;
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::WaitVCU:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_protocolECU->Test_RpmPhaseVrTestResponse(m_ProtDataECU, &m_request);
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::WaitVCUResponse;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::WaitVCUResponse:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::TestValidation;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::TestValidation:
        {
            switch(m_test_state)
            {
                case Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude].frequencyValue < uperExtraLowRpmLimit && m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude].frequencyValue > lowerExtraLowRpmLimit)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude].signalType<<" errado";
                        m_testResult.description[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude] = "Valor de baixo RPM Hall fora do esperado no teste com alta amplitude."
                                                                                                                          "Valor de RPM Lido: "+QString::number(m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude].frequencyValue);
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::SetTesterLowSpeedLowAmplitude;
                }
                break;

                case Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude].frequencyValue < uperExtraLowRpmLimit && m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude].frequencyValue > lowerExtraLowRpmLimit)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude].signalType<<" errado";
                        m_testResult.description[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude] = "Valor de baixo RPM Hall fora do esperado no teste com baixa amplitude."
                                                                                                                         "Valor de RPM Lido: "+QString::number(m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedLowAmplitude].frequencyValue);
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::SetTesterHighSpeedHighAmplitude;
                }
                break;

                case Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude].frequencyValue < uperHighRpmLimit && m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude].frequencyValue > lowerHighRpmLimit)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude].signalType<<" errado";
                        m_testResult.description[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude] = "Valor de alto RPM Hall fora do esperado no teste com alta amplitude."
                                                                                                                           "Valor de RPM Lido: "+QString::number(m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedHighAmplitude].frequencyValue);
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_PhaseHall::State::SetTesterHighSpeedLowAmplitude;
                }
                break;

                case Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude].frequencyValue < uperHighRpmLimit && m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude].frequencyValue > lowerHighRpmLimit)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude].signalType<<" errado";
                        m_testResult.description[Test_FTSensorInputVerify_PhaseHall::Test_State::LowSpeedHighAmplitude] = "Valor de baixo RPM Hall fora do esperado no teste com baixo amplitude."
                                                                                                                          "Valor de RPM Lido: "+QString::number(m_VCUtestResponse[Test_FTSensorInputVerify_PhaseHall::Test_State::HighSpeedLowAmplitude].frequencyValue);
                        m_errorCounter++;
                    }
                    if(m_errorCounter != 0)
                    {
                        m_errorCounter = 0;
                        m_state = Test_FTSensorInputVerify_PhaseHall::State::SendToNOKBuffer;
                        testPass = false;
                    }
                    else
                    {
                        m_state = Test_FTSensorInputVerify_PhaseHall::State::SendToOKBuffer;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::SendToOKBuffer:
        {
            m_testResult.result = TestResult::Pass;
            testState = Pass;
            emit sendMessageToTextBox("Teste de Fase Hall APROVADO");
            emit testStateUpdate(testState, groupName, name);
            m_state = Test_FTSensorInputVerify_PhaseHall::State::End;
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::SendToNOKBuffer:
        {
            m_testResult.result = TestResult::Fail;
            testState = Fail;
            emit sendMessageToTextBox("Teste de Fase Hall REPROVADO");
            emit testStateUpdate(testState, groupName, name);
            m_state = Test_FTSensorInputVerify_PhaseHall::State::End;
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::End:
        {
            m_TestResultController->sendResultToDatabase(&m_testResult);

            m_testResultList.append(&m_testResult);
            emit Signal_FTSensorInputVerify_PhaseHall_End();
            m_state = Test_FTSensorInputVerify_PhaseHall::State::Idle;
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::Canceled:
        {
            m_state = Test_FTSensorInputVerify_PhaseHall::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTSensorInputVerify_PhaseHall::State::Idle:
        {
            m_testResult.group.clear();
            m_testResult.name.clear();
            m_testResult.lote.clear();
            m_testResult.serie.clear();
            m_testResult.testerId.clear();
            m_testResult.description.clear();
            m_testResult.result = TestResult::NotTested;
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTSensorInputVerify_PhaseHall::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTSensorInputVerify_PhaseHall::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTSensorInputVerify_PhaseHall* device = static_cast<Test_FTSensorInputVerify_PhaseHall*>(instance);
    device->RxPackets.append(packet);
}

Test_FTSensorInputVerify_PhaseHall::VCUtestResponse Test_FTSensorInputVerify_PhaseHall::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;

    int _offset = 3;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            qDebug() << "Resposta Recebida";

            _VCUtestResponse.testType = m_request->Response.Payload[0];
            _VCUtestResponse.signalType = m_request->Response.Payload[1];
            _VCUtestResponse.signalState = m_request->Response.Payload[2];
            _VCUtestResponse.frequencyValue = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);
        }
    }
    return _VCUtestResponse;
}

void Test_FTSensorInputVerify_PhaseHall::slot_CancelButtonClicked()
{
    m_state = Test_FTSensorInputVerify_PhaseHall::State::Canceled;
}
