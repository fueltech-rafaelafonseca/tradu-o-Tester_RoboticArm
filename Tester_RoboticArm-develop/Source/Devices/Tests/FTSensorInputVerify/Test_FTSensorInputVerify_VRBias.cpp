#include "Test_FTSensorInputVerify_VRBias.h"

Test_FTSensorInputVerify_VRBias::Test_FTSensorInputVerify_VRBias(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                 FT_Prot_V2_Comm* protocolECU,
                                                                 Process_Controller* processCtrl,
                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                 QVector<TestResult*>& testResultList,
                                                                 TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTSensorInputVerify_VRBias::State::Start),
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
    m_VCUtestResponse.resize(6);

    testPass = false;

    testState = NotTested;
    boardType = Placa_A;

    m_configFinished = false;
}

bool Test_FTSensorInputVerify_VRBias::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTSensorInputVerify_VRBias::State::Start:
        {
            emit Signal_FTSensorInputVerify_VRBias_Start();
            m_state = Test_FTSensorInputVerify_VRBias::State::SetTester;
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::ProtocolConfiguration:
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

            if(dcLevel == "+2.5")
            {
                m_testerConfig.dcLevel = DC_POS_2V5;
                m_ECUConfig.dcLevel = DC_POS_2V5;
                m_configFinished = true;
            }

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTSensorInputVerify_VRBias::State::SetTester;
            }
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::SetTester:
        {
            m_testerConfig.acLevel = AC_1V0;
            m_testerConfig.rpm = Low;
            m_test_state = Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTRpmVrInputConfig(m_ProtDataTester, m_testerConfig.phonic, m_testerConfig.phase, m_testerConfig.acLevel, m_testerConfig.dcLevel, m_testerConfig.rpm, &m_request);
            }
            m_state = Test_FTSensorInputVerify_VRBias::State::SendInfoToVCU;
        }
        break;


        case Test_FTSensorInputVerify_VRBias::State::SendInfoToVCU:
        {
            switch(m_test_state)
            {
                case Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor:
                {
                    m_ECUConfig.frequency = Low;
                    m_ECUConfig.acLevel = AC_1V0;
                    m_ECUConfig.testType = PhonicSensor;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_test_state = Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor;
                    m_state = Test_FTSensorInputVerify_VRBias::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor:
                {
                    m_ECUConfig.frequency = Low;
                    m_ECUConfig.acLevel = AC_1V0;
                    m_ECUConfig.testType = PhaseSensor;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_test_state = Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1;
                    m_state = Test_FTSensorInputVerify_VRBias::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1:
                {
                    m_ECUConfig.frequency = Low;
                    m_ECUConfig.acLevel = AC_1V0;
                    m_ECUConfig.testType = VRSensor1;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_test_state = Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2;
                    m_state = Test_FTSensorInputVerify_VRBias::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2:
                {
                    m_ECUConfig.frequency = Low;
                    m_ECUConfig.acLevel = AC_1V0;
                    m_ECUConfig.testType = VRSensor2;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_test_state = Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3;
                    m_state = Test_FTSensorInputVerify_VRBias::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3:
                {
                    m_ECUConfig.frequency = Low;
                    m_ECUConfig.acLevel = AC_1V0;
                    m_ECUConfig.testType = VRSensor3;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_test_state = Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4;
                    m_state = Test_FTSensorInputVerify_VRBias::State::WaitVCU;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4:
                {
                    m_ECUConfig.frequency = Low;
                    m_ECUConfig.acLevel = AC_1V0;
                    m_ECUConfig.testType = VRSensor4;
                    m_protocolECU->Test_RpmPhaseVrTest(m_ProtDataECU, m_ECUConfig.testType, m_ECUConfig.signalType, m_ECUConfig.acLevel, m_ECUConfig.dcLevel, &m_request);
                    m_state = Test_FTSensorInputVerify_VRBias::State::WaitVCU;
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::WaitVCU:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_VRBias::State::TestValidation;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::TestValidation:
        {
            switch(m_test_state)
            {
                case Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhonicSensor].signalType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_VRBias::State::SetTester;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::PhaseSensor].signalType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_VRBias::State::SetTester;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor1].signalType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_VRBias::State::SetTester;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor2].signalType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_VRBias::State::SetTester;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor3].signalType<<" errado";
                        m_errorCounter++;
                    }
                    m_state = Test_FTSensorInputVerify_VRBias::State::SetTester;
                }
                break;

                case Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4:
                {
                    m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4] = readReponse(&m_request);
                    if(m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4].frequencyValue == 0x1)
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4].signalType<<" certo";
                    }
                    else
                    {
                        qDebug() << "VCU leu "<<m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4].testType<< m_VCUtestResponse[Test_FTSensorInputVerify_VRBias::Test_State::VRSensor4].signalType<<" errado";
                        m_errorCounter++;
                    }
                    if(m_errorCounter > 0)
                    {
                        m_errorCounter = 0;
                        m_state = Test_FTSensorInputVerify_VRBias::State::SendToNOKBuffer;
                        testPass = false;
                    }
                    else
                    {
                        m_errorCounter = 0;
                        m_state = Test_FTSensorInputVerify_VRBias::State::SendToOKBuffer;
                        testPass = true;
                    }
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::SendToOKBuffer:
        {
            m_state = Test_FTSensorInputVerify_VRBias::State::End;
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::SendToNOKBuffer:
        {
            m_state = Test_FTSensorInputVerify_VRBias::State::End;
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::End:
        {
            emit Signal_FTSensorInputVerify_VRBias_End();
            m_state = Test_FTSensorInputVerify_VRBias::State::Idle;
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::Canceled:
        {
            m_state = Test_FTSensorInputVerify_VRBias::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTSensorInputVerify_VRBias::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTSensorInputVerify_VRBias::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTSensorInputVerify_VRBias::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTSensorInputVerify_VRBias* device = static_cast<Test_FTSensorInputVerify_VRBias*>(instance);
    device->RxPackets.append(packet);
}

Test_FTSensorInputVerify_VRBias::VCUtestResponse Test_FTSensorInputVerify_VRBias::readReponse(FT_Prot_V2_Requests *m_request)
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

void Test_FTSensorInputVerify_VRBias::slot_CancelButtonClicked()
{
    m_state = Test_FTSensorInputVerify_VRBias::State::Canceled;
}
