#include "Test_FTAnalogOutputVerify_ValidationVoltage.h"

Test_FTAnalogOutputVerify_ValidationVoltage::Test_FTAnalogOutputVerify_ValidationVoltage(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                         FT_Prot_V2_Comm* protocolECU,
                                                                                         Process_Controller* processCtrl,
                                                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                         QVector<TestResult*>& testResultList,
                                                                                         TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTAnalogOutputVerify_ValidationVoltage::State::Start),
    m_TimeStamp(0),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU),
    m_testResultList(testResultList),
    m_TestResultController(testResultController)
{
    //m_ChannelECU = 15;
    m_Channel = 15;
    m_ChannelECU = 0;

    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    testPass = true;

    m_configFinished = false;

    m_channelResult.resize(20);
}

bool Test_FTAnalogOutputVerify_ValidationVoltage::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTAnalogOutputVerify_ValidationVoltage::State::Start:
        {
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit Signal_FTAnalogOutputVerify_ValidationVoltage_Start();
            m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::ProtocolConfiguration;
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::ProtocolConfiguration:
        {
            if(testType == "Tensão de Validação")
            {
                m_ECUConfig.testType = ValidationVoltage;
//                m_testResult.group = groupName;
//                m_testResult.name = name;
//                m_testResult.lote = lote;
//                m_testResult.serie = serie;
//                m_configFinished = true;
            }
            else if (testType == "Tempo de Resposta")
            {
                m_ECUConfig.testType = ResponseTime;
//                m_testResult.group = groupName;
//                m_testResult.name = name;
//                m_testResult.lote = lote;
//                m_testResult.serie = serie;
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
                    m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::Start;
                }
            }

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::SetVCUChannel;
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::SetVCUChannel:
        {
            m_ECUConfig.voltage = 5;
            if(m_ChannelECU <= lastChannel)
            {
                m_protocolECU->Test_RequestAnalogOutputAct(m_ProtDataECU, m_ChannelECU, m_ECUConfig.voltage, &m_request);
                m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::WaitVCU;
            }
            else
            {
                m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::End;
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::SendInfoToTester;
                }
                else
                {
                    m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::SetVCUChannel;
                }
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::SendInfoToTester:
        {
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTAnalogOutputRead(m_ProtDataTester, m_Channel, &m_request); //Manda para a Placa C a configuração
            }
            m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::WaitTester;
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::WaitTester:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::ChannelValidation;
                }
                else
                {
                    m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::SendInfoToTester;
                }
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::ChannelValidation:
        {
            m_channelResult[m_Channel] = readReponse(&m_request);
            if(m_channelResult[m_Channel].voltage > lowerLimitAct && m_channelResult[m_Channel].voltage < uperLimitAct)
            {
                qDebug() << "Tensão OK! Canal"<<m_ChannelECU+1<<"acionado a VCC corretamente";
            }
            else
            {
                qDebug() << "Canal"<<m_ChannelECU+1<<"não acionado a VCC.";
                m_errorCounter++;
            }
            m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::TurnOFFChannel;
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::TurnOFFChannel:
        {
            m_ECUConfig.voltage = 0;
            m_protocolECU->Test_RequestAnalogOutputAct(m_ProtDataECU, m_ChannelECU, m_ECUConfig.voltage, &m_request);
            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {                
                m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_Channel++;
                    m_ChannelECU++;
                    m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::SetVCUChannel;
                }
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_Channel++;
                    m_ChannelECU++;
                    m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::SetVCUChannel;
                }
            }
        }
        break;


        case Test_FTAnalogOutputVerify_ValidationVoltage::State::End:
        {
            emit Signal_FTAnalogOutputVerify_ValidationVoltage_End();
            m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::Idle;
            return true;
        }
        break;

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::Canceled:
        {
            m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }

        case Test_FTAnalogOutputVerify_ValidationVoltage::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTAnalogOutputVerify_ValidationVoltage::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTAnalogOutputVerify_ValidationVoltage* device = static_cast<Test_FTAnalogOutputVerify_ValidationVoltage*>(instance);
    device->RxPackets.append(packet);
}

Test_FTAnalogOutputVerify_ValidationVoltage::channelResult Test_FTAnalogOutputVerify_ValidationVoltage::readReponse(FT_Prot_V2_Requests *m_request)
{
    channelResult _channelResut;
    int _offset = 1;

    if (!m_request->haveError)
    {
            if (m_ID.FromStream(m_request->Response.Payload))
            {
//            qDebug() << "Resposta Recebida";

                _channelResut.channel = m_request->Response.Payload[0];

                _channelResut.voltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);;

//            qDebug() << "Canal"<< _channelResut.channel;
//            qDebug() << "Tensão" << _channelResut.voltage;
            }
    }

    return _channelResut;
}

void Test_FTAnalogOutputVerify_ValidationVoltage::slot_CancelButtonClicked()
{
    m_state = Test_FTAnalogOutputVerify_ValidationVoltage::State::Canceled;
}
