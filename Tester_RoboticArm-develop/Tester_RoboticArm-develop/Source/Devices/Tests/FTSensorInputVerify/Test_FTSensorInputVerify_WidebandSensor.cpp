#include "Test_FTSensorInputVerify_WidebandSensor.h"
#include "qglobal.h"

Test_FTSensorInputVerify_WidebandSensor::Test_FTSensorInputVerify_WidebandSensor(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                 FT_Prot_V2_Comm* protocolECU,
                                                                                 Process_Controller* processCtrl,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                 QVector<TestResult*>& testResultList,
                                                                                 TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTSensorInputVerify_WidebandSensor::State::Start),
    m_wideband_state(Test_FTSensorInputVerify_WidebandSensor::WideBandState::LSU_State),
    m_lambdaValue_state(Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Poor_State),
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
    m_Channel = 1;
    m_ChannelECU = 1;

    m_errorCounter = 0;

    testPass = false;

    testState = NotTested;
    boardType = Placa_A;

    m_configFinished = false;
}

bool Test_FTSensorInputVerify_WidebandSensor::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTSensorInputVerify_WidebandSensor::State::Start:
        {
            emit Signal_FTSensorInputVerify_WidebandSensor_Start();
            m_state = Test_FTSensorInputVerify_WidebandSensor::State::ProtocolConfiguration;
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::ProtocolConfiguration:
        {

        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::SetWidebandType:
        {
            if(m_Channel <= numberOfChannels)
            {
                switch(m_wideband_state)
                {
                    case Test_FTSensorInputVerify_WidebandSensor::WideBandState::LSU_State:
                    {
                        m_testerConfig.widebandType = LSU;
                        m_ECUConfig.widebandType = LSU;
                        m_state = Test_FTSensorInputVerify_WidebandSensor::State::SetLambaValue;
                    }
                    break;

                    case Test_FTSensorInputVerify_WidebandSensor::WideBandState::NTK_State:
                    {
                        m_testerConfig.widebandType = NTK;
                        m_ECUConfig.widebandType = NTK;
                        m_state = Test_FTSensorInputVerify_WidebandSensor::State::SetLambaValue;
                    }
                    break;
                }
            }
            else if (m_errorCounter > 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTSensorInputVerify_WidebandSensor::State::SendToNOKBuffer;
            }
            else
            {
                m_state = Test_FTSensorInputVerify_WidebandSensor::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::SetLambaValue:
        {
            switch(m_lambdaValue_state)
            {
            case Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Poor_State:
                {
                    m_testerConfig.lambdaValue = Poor;
                    foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                    {
                        protocolTester->Tester_FTWidebandTestConfig(m_ProtDataTester, m_testerConfig.lambdaValue, m_testerConfig.lambdaValue, m_Channel, &m_request);
                    }
                    m_state = Test_FTSensorInputVerify_WidebandSensor::State::WaitTester;
                }
                break;

            case Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Stoichiometry_State:
                {
                    m_testerConfig.lambdaValue = Stoichiometry;
                    foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                    {
                        protocolTester->Tester_FTWidebandTestConfig(m_ProtDataTester, m_testerConfig.lambdaValue, m_testerConfig.lambdaValue, m_Channel, &m_request);
                    }
                    m_state = Test_FTSensorInputVerify_WidebandSensor::State::WaitTester;
                }
                break;

            case Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Rich_State:
                {
                    m_testerConfig.lambdaValue = Rich;
                    foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                    {
                        protocolTester->Tester_FTWidebandTestConfig(m_ProtDataTester, m_testerConfig.lambdaValue, m_testerConfig.lambdaValue, m_Channel, &m_request);
                    }
                    m_state = Test_FTSensorInputVerify_WidebandSensor::State::WaitTester;
                }
                break;
            }
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::WaitTester:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_WidebandSensor::State::SendInfoToVCU;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::SendInfoToVCU:
        {
            m_protocolECU->Test_RequestWidebandTest(m_ProtDataECU, m_ECUConfig.widebandType, m_ChannelECU, &m_request);
            m_state = Test_FTSensorInputVerify_WidebandSensor::State::WaitVCU;
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_WidebandSensor::State::ChannelValidation;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::ChannelValidation:
        {
            m_VCUtestResponse[m_ChannelECU] = readReponse(&m_request);
            while(m_VCUtestResponse[m_ChannelECU].isValid != 0x1)
            {
                m_VCUtestResponse[m_ChannelECU] = readReponse(&m_request);
            }
            if(m_VCUtestResponse[m_ChannelECU].isValid == 0x1)
            {
                switch(m_lambdaValue_state)
                {
                case Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Poor_State:
                    {
                        if(m_VCUtestResponse[m_ChannelECU].lambdaValue > lowerPoorLambda && m_VCUtestResponse[m_ChannelECU].lambdaValue < uperPoorLambda)
                        {
                            qDebug() << "Leu Corretamente o Lambda Pobre";
                        }
                        else
                        {
                            qDebug() << "Leu Errado o Lambda Pobre";
                            m_errorCounter++;
                        }
                        m_state = Test_FTSensorInputVerify_WidebandSensor::State::SetLambaValue;
                        m_lambdaValue_state = Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Stoichiometry_State;
                    }
                    break;

                case Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Stoichiometry_State:
                    {
                        if(m_VCUtestResponse[m_ChannelECU].lambdaValue > lowerPoorLambda && m_VCUtestResponse[m_ChannelECU].lambdaValue < uperPoorLambda)
                        {
                            qDebug() << "Leu Corretamente o Lambda Estequimétrico";
                        }
                        else
                        {
                            qDebug() << "Leu Errado o Lambda Estequiométrico";
                            m_errorCounter++;
                        }
                        m_state = Test_FTSensorInputVerify_WidebandSensor::State::SetLambaValue;
                        m_lambdaValue_state = Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Rich_State;
                    }
                    break;

                case Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Rich_State:
                    {
                        if(m_VCUtestResponse[m_ChannelECU].lambdaValue > lowerPoorLambda && m_VCUtestResponse[m_ChannelECU].lambdaValue < uperPoorLambda)
                        {
                            qDebug() << "Leu Corretamente o Lambda Rico";
                        }
                        else
                        {
                            qDebug() << "Leu Errado o Lambda Rico";
                            m_errorCounter++;
                        }
                        m_Channel++;
                        m_ChannelECU++;
                        m_state = Test_FTSensorInputVerify_WidebandSensor::State::SetWidebandType;
                        m_wideband_state = Test_FTSensorInputVerify_WidebandSensor::WideBandState::NTK_State;
                        m_lambdaValue_state = Test_FTSensorInputVerify_WidebandSensor::LambdaValueState::Poor_State;
                    }
                    break;
                }
            }
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::SendToOKBuffer:
        {
            m_state = Test_FTSensorInputVerify_WidebandSensor::State::End;
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::SendToNOKBuffer:
        {
            m_state = Test_FTSensorInputVerify_WidebandSensor::State::End;
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::End:
        {
            emit Signal_FTSensorInputVerify_WidebandSensor_End();
            m_state = Test_FTSensorInputVerify_WidebandSensor::State::Idle;
            return true;
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::Canceled:
        {
            m_state = Test_FTSensorInputVerify_WidebandSensor::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTSensorInputVerify_WidebandSensor::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTSensorInputVerify_WidebandSensor::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTSensorInputVerify_WidebandSensor::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTSensorInputVerify_WidebandSensor* device = static_cast<Test_FTSensorInputVerify_WidebandSensor*>(instance);
    device->RxPackets.append(packet);
}

Test_FTSensorInputVerify_WidebandSensor::VCUtestResponse Test_FTSensorInputVerify_WidebandSensor::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;
    int _offset = 0;

    if (!m_request->haveError)
    {
            if (m_ID.FromStream(m_request->Response.Payload))
            {
//                qDebug() << "Resposta Recebida";

                _VCUtestResponse.lambdaValue = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);
                _VCUtestResponse.isValid = m_request->Response.Payload[4];

//                qDebug() << "Tipo de Teste"<< _VCUtestResponse.testType;
//                qDebug() << "Tipo do Sinal" << _VCUtestResponse.signalType;
//                qDebug() << "Resultado" << _VCUtestResponse.result;
            }
    }
    return _VCUtestResponse;
}

void Test_FTSensorInputVerify_WidebandSensor::slot_CancelButtonClicked()
{
    m_state = Test_FTSensorInputVerify_WidebandSensor::State::Canceled;
}
