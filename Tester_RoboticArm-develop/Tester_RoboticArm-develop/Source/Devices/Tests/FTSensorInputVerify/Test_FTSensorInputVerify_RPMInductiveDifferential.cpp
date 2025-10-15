#include "Test_FTSensorInputVerify_RPMInductiveDifferential.h"

Test_FTSensorInputVerify_RPMInductiveDifferential::Test_FTSensorInputVerify_RPMInductiveDifferential(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                                     FT_Prot_V2_Comm* protocolECU,
                                                                                                     Process_Controller* processCtrl,
                                                                                                     FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                                     FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                                     QVector<TestResult*>& testResultList,
                                                                                                     TestResult_Controller *testResultController):
    RxPackets(),
    m_state(Test_FTSensorInputVerify_RPMInductiveDifferential::State::Start),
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

    testPass = false;

    testState = NotTested;
    boardType = Placa_A;

    m_configFinished = false;
}

bool Test_FTSensorInputVerify_RPMInductiveDifferential::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::Start:
        {
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit Signal_FTSensorInputVerify_RPMInductiveDifferential_Start();
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::ProtocolConfiguration;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::ProtocolConfiguration:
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
//                m_configFinished = true;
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
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::Start;
                }
            }

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterLowSpeedHighAmplitude;
            }
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterLowSpeedHighAmplitude:
        {
            m_testerConfig.acLevel = AC_5V0;
            m_testerConfig.rpm = Extra_Low;
            m_test_state = Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterLowSpeedLowAmplitude:
        {
            m_testerConfig.acLevel = AC_1V0;
            m_testerConfig.rpm = Extra_Low;
            m_test_state = Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterHighSpeedHighAmplitude:
        {
            m_testerConfig.acLevel = AC_5V0;
            m_testerConfig.rpm = High;
            m_test_state = Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterHighSpeedLowAmplitude:
        {
            m_testerConfig.acLevel = AC_1V0;
            m_testerConfig.rpm = High;
            m_test_state = Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitTester;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitTester:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SendInfoToVCU;
//                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterLowSpeedHighAmplitude;
                }
//                else
//                {
//                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterLowSpeedHighAmplitude;
//                }
            }
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::SendInfoToVCU:
        {
            switch(m_test_state)
            {
                case Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude:
                {
                    m_ECUConfig.frequency = Extra_Low;
                    m_ECUConfig.acLevel = AC_5V0;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude:
                {
                    m_ECUConfig.frequency = Extra_Low;
                    m_ECUConfig.acLevel = AC_1V0;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude:
                {
                    m_ECUConfig.frequency = High;
                    m_ECUConfig.acLevel = AC_5V0;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude:
                {
                    m_ECUConfig.frequency = High;
                    m_ECUConfig.acLevel = AC_1V0;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitVCU;
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::WaitVCU:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::TestValidation;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::TestValidation:
        {
            switch(m_test_state)
            {
                case Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedHighAmplitude].signalType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterLowSpeedLowAmplitude;
                }
                break;

                case Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::LowSpeedLowAmplitude].signalType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterHighSpeedHighAmplitude;
                }
                break;

                case Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedHighAmplitude].signalType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SetTesterHighSpeedLowAmplitude;
                }
                break;

                case Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_RPMInductiveDifferential::Test_State::HighSpeedLowAmplitude].signalType<<" errado";
                        m_errorCounter++;
                    }
                    if(m_errorCounter > 0)
                    {
                        m_errorCounter = 0;
                        m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SendToNOKBuffer;
                        testPass = false;
                    }
                    else
                    {
                        m_errorCounter = 0;
                        m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::SendToOKBuffer;
                        testPass = true;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::SendToOKBuffer:
        {
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::End;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::SendToNOKBuffer:
        {
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::End;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::End:
        {
            emit Signal_FTSensorInputVerify_RPMInductiveDifferential_End();
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::Idle;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::Canceled:
        {
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTSensorInputVerify_RPMInductiveDifferential::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTSensorInputVerify_RPMInductiveDifferential::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTSensorInputVerify_RPMInductiveDifferential* device = static_cast<Test_FTSensorInputVerify_RPMInductiveDifferential*>(instance);
    device->RxPackets.append(packet);
}

Test_FTSensorInputVerify_RPMInductiveDifferential::VCUtestResponse Test_FTSensorInputVerify_RPMInductiveDifferential::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            qDebug() << "Resposta Recebida";

            _VCUtestResponse.testType = m_request->Response.Payload[0];
            _VCUtestResponse.signalType = m_request->Response.Payload[1];
//            _VCUtestResponse.result = m_request->Response.Payload[2];

            qDebug() << "Tipo de Teste"<< _VCUtestResponse.testType;
            qDebug() << "Tipo do Sinal" << _VCUtestResponse.signalType;
//            qDebug() << "Resultado" << _VCUtestResponse.result;
        }
    }
    return _VCUtestResponse;
}

void Test_FTSensorInputVerify_RPMInductiveDifferential::slot_CancelButtonClicked()
{
    m_state = Test_FTSensorInputVerify_RPMInductiveDifferential::State::Canceled;
}
