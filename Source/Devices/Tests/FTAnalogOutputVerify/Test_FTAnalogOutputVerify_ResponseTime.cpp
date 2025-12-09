#include "Test_FTAnalogOutputVerify_ResponseTime.h"

Test_FTAnalogOutputVerify_ResponseTime::Test_FTAnalogOutputVerify_ResponseTime(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                               FT_Prot_V2_Comm* protocolECU,
                                                                               Process_Controller* processCtrl,
                                                                               FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                               FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                               QVector<TestResult *> &testResultList,
                                                                               TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTAnalogOutputVerify_ResponseTime::State::Start),
    m_TimeStamp(0),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU),
    m_testResultList(testResultList),
    m_TestResultController(testResultController)
{
    m_ChannelECU = 15;
    m_Channel = 15;

    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    testPass = false;

    m_configFinished = false;

    m_channelResult.resize(5);
}

bool Test_FTAnalogOutputVerify_ResponseTime::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTAnalogOutputVerify_ResponseTime::State::Start:
        {
            emit Signal_FTAnalogOutputVerify_ResponseTime_Start();
            m_state = Test_FTAnalogOutputVerify_ResponseTime::State::ProtocolConfiguration;
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::ProtocolConfiguration:
        {
            if(testType == "Tensão de Validação")
            {
                m_ECUConfig.testType = ValidationVoltage;
                m_testResult.group = groupName;
                m_testResult.name = name;
                m_testResult.lote = lote;
                m_testResult.serie = serie;
                m_configFinished = true;
            }
            else if (testType == "Tempo de Resposta")
            {
                m_ECUConfig.testType = ResponseTime;
                m_testResult.group = groupName;
                m_testResult.name = name;
                m_testResult.lote = lote;
                m_testResult.serie = serie;
                m_configFinished = true;
            }

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {                    
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
//                m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SetVCUChannel;
                m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SendInfoToTester;
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::SetVCUChannel:
        {
            m_ECUConfig.voltage = 5;
            if(m_ChannelECU <= lastChannel)
            {
                m_protocolECU->Test_RequestAnalogOutputAct(m_ProtDataECU, m_ChannelECU, m_ECUConfig.voltage, &m_request);
                m_state = Test_FTAnalogOutputVerify_ResponseTime::State::WaitVCU;
            }
            else
            {
                m_state = Test_FTAnalogOutputVerify_ResponseTime::State::End;
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SendInfoToTester;
                }
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::SendInfoToTester:
        {
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTAnalogOutputResponseTime(m_ProtDataTester, m_Channel, &m_request); //Manda para a Placa C a configuração
            }
            m_TimeRef = QDateTime::currentMSecsSinceEpoch();;
            m_state = Test_FTAnalogOutputVerify_ResponseTime::State::WaitTester;
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::WaitTester:
        {
            if(QDateTime::currentMSecsSinceEpoch() - m_TimeRef > 11000)
            {
                if(m_request.isFinished)
                {
                    if(!m_request.haveError)
                    {
                        m_state = Test_FTAnalogOutputVerify_ResponseTime::State::ChannelValidation;
                    }
                    else
                    {
                        m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SendInfoToTester;
                    }
                }
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::ChannelValidation:
        {
            m_channelResult[m_Channel-15] = readReponse(&m_request);

            if(m_channelResult[m_Channel-15].overshoot > 5)
            {
                qDebug() << "Overshoot acima do esperado.";
            }

            if(m_channelResult[m_Channel-15].settlingTime > 0.5)
            {
                qDebug() << "Tempo de Resposta acima do esperado.";
            }
//            m_state = Test_FTAnalogOutputVerify_ResponseTime::State::TurnOFFChannel;
            m_Channel++;
            m_ChannelECU++;
            m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SendInfoToTester;
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::TurnOFFChannel:
        {
            m_ECUConfig.voltage = 0;
            m_protocolECU->Test_RequestAnalogOutputAct(m_ProtDataECU, m_ChannelECU, m_ECUConfig.voltage, &m_request);
            if(m_errorCounter > 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {
                m_errorCounter = 0;
                m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SendToOKBuffer;
                testPass = true;
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_Channel++;
                    m_ChannelECU++;
                    m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SetVCUChannel;
                }
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_Channel++;
                    m_ChannelECU++;
                    m_state = Test_FTAnalogOutputVerify_ResponseTime::State::SetVCUChannel;
                }
            }
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::End:
        {
            emit Signal_FTAnalogOutputVerify_ResponseTime_End();
            m_state = Test_FTAnalogOutputVerify_ResponseTime::State::Idle;
            return true;
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::Canceled:
        {
            m_state = Test_FTAnalogOutputVerify_ResponseTime::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTAnalogOutputVerify_ResponseTime::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTAnalogOutputVerify_ResponseTime::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTAnalogOutputVerify_ResponseTime::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTAnalogOutputVerify_ResponseTime* device = static_cast<Test_FTAnalogOutputVerify_ResponseTime*>(instance);
    device->RxPackets.append(packet);
}

Test_FTAnalogOutputVerify_ResponseTime::channelResult Test_FTAnalogOutputVerify_ResponseTime::readReponse(FT_Prot_V2_Requests *m_request)
{
    channelResult _channelResult;
    int _offset = 1;
    double _maxValue;
    double _settlingThreshold;
    int _startSettlingIndex = -1;
    int _endSettlingIndex = -1;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
//            qDebug() << "Resposta Recebida";

            _channelResult.channel = m_request->Response.Payload[0];

            int _payloadSize = (m_request->Response.Payload.size() / 2) + 1;

            _channelResult.voltage.resize(_payloadSize);

            for(int _count = 1; _count < _payloadSize; _count++)
            {
                _channelResult.voltage[_count] = DataConverters::ArrayToUInt16(m_request->Response.Payload, _offset, true);
                qDebug() << _channelResult.voltage[_count];
            }

            _maxValue = *std::max(_channelResult.voltage.begin(), _channelResult.voltage.end());

            _channelResult.overshoot = ((_maxValue - _channelResult.voltage.last()) / _channelResult.voltage.last()) * 100; //vai responder o valor do overshoot em porcentagem


            _settlingThreshold = 0.05 * _channelResult.voltage.last(); // 5% da amplitude final
            for (int i = 0; i < _channelResult.voltage.size(); ++i)
            {
                if (_startSettlingIndex == -1 && _channelResult.voltage[i] >= _settlingThreshold)
                {
                    _startSettlingIndex = i;
                }

                if (_startSettlingIndex != -1 && _channelResult.voltage[i] <= _settlingThreshold)
                {
                    _endSettlingIndex = i;
                    break;
                }
            }

            if (_startSettlingIndex != -1 && _endSettlingIndex != -1) {
                _channelResult.settlingTime = (_endSettlingIndex - _startSettlingIndex) * 0.01;
                qDebug() << "Tempo de acomodação:" << _channelResult.settlingTime;
            }
        }
    }

    return _channelResult;
}

void Test_FTAnalogOutputVerify_ResponseTime::slot_CancelButtonClicked()
{
    m_state = Test_FTAnalogOutputVerify_ResponseTime::State::Canceled;
}
