#include "Test_FTInternalSourceVerify_1V8RT.h"

Test_FTInternalSourceVerify_1V8RT::Test_FTInternalSourceVerify_1V8RT(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                         Process_Controller* processCtrl,
                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                         QVector<TestResult*>& testResultList,
                                                         TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTInternalSourceVerify_1V8RT::State::Start),
    m_TimeStamp(0),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_protocolTesterVector(protocolTesterVec),
    m_testResultList(testResultList),
    m_TestResultController(testResultController)
{
    m_Channel = 0;

    //CONFIGURAÇÃO DA PLACA B
    m_testerConfig.outputState = OFF;

    m_channelResult.resize(13);

    testPass = true;
    m_testResult.result = TestResult::NotTested;
    testState = NotTested;
    boardType = Placa_A;
}

bool Test_FTInternalSourceVerify_1V8RT::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTInternalSourceVerify_1V8RT::State::Start:
        {
            emit Signal_FTInternalSourceVerify_Start();
            m_state = Test_FTInternalSourceVerify_1V8RT::State::TurnOnECU;
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::TurnOnECU:
        {
            m_testerConfig.outputState = ON;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_TurnOnOff(m_ProtDataTester, m_testerConfig.outputState, ECU, &m_request);
            }
            m_state = Test_FTInternalSourceVerify_1V8RT::State::WaitECUTurnOn;
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::WaitECUTurnOn:
        {
            if(m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTInternalSourceVerify_1V8RT::State::SetChannel;
                }
                else
                {
                    m_state = Test_FTInternalSourceVerify_1V8RT::State::TurnOnECU;
                }
            }
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::SetChannel:
        {
            m_Channel++;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTInternalSourcesVerify(m_ProtDataTester, m_Channel, &m_request);
            }
            m_state = Test_FTInternalSourceVerify_1V8RT::State::ChannelValidation;
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::ChannelValidation:
        {
            if(m_request.isFinished)
            {
                m_channelResult[m_Channel] = readReponse(&m_request);
                switch(m_Channel)
                {
                    case Voltage_1:
                    {
                        if(m_channelResult[m_Channel].voltage > pvpwrLower && m_channelResult[m_Channel].voltage < pvpwrUpper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_2:
                    {
                        if(m_channelResult[m_Channel].voltage > vpiLower && m_channelResult[m_Channel].voltage < vpiUpper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_3:
                    {
                        if(m_channelResult[m_Channel].voltage > v5vsensorsLower && m_channelResult[m_Channel].voltage < v5vsensorsUpper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_4:
                    {
                        if(m_channelResult[m_Channel].voltage > v3v8interfaceLower && m_channelResult[m_Channel].voltage < v3v8interfaceUpper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_5:
                    {
                        if(m_channelResult[m_Channel].voltage > vccLower && m_channelResult[m_Channel].voltage < vccUpper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_6:
                    {
                        if(m_channelResult[m_Channel].voltage > v1v25Lower && m_channelResult[m_Channel].voltage < v1v25Upper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_7:
                    {
                        if(m_channelResult[m_Channel].voltage > v1v8Lower && m_channelResult[m_Channel].voltage < v1v8Upper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_8:
                    {
                        if(m_channelResult[m_Channel].voltage > v3v3Lower && m_channelResult[m_Channel].voltage < v3v3Upper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_9:
                    {
                        if(m_channelResult[m_Channel].voltage > v5vanLower && m_channelResult[m_Channel].voltage < v5vanUpper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_10:
                    {
                        if(m_channelResult[m_Channel].voltage > v2v5Lower && m_channelResult[m_Channel].voltage < v2v5Upper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_11:
                    {
                        if(m_channelResult[m_Channel].voltage > v1vrtLower && m_channelResult[m_Channel].voltage < v1vrtUpper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;

                    case Voltage_12:
                    {
                        if(m_channelResult[m_Channel].voltage > v1v8rtLower && m_channelResult[m_Channel].voltage < v1v8rtUpper)
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                        }
                        else
                        {
                            qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                            m_errorCounter++;
                        }
                    }
                    break;
                }
                if(m_errorCounter != 0)
                {
                    m_errorCounter = 0;
                    m_state = Test_FTInternalSourceVerify_1V8RT::State::SendToNOKBuffer;
                    testPass = false;
                }
                else
                {                    
                    m_state = Test_FTInternalSourceVerify_1V8RT::State::SendToOKBuffer;
                }
            }
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::SendToOKBuffer:
        {
            //MANDA PARA O BUFFER DE OK
            if(m_Channel < 12)
            {
               m_state = Test_FTInternalSourceVerify_1V8RT::State::SetChannel;
            }
            else
            {
                m_state = Test_FTInternalSourceVerify_1V8RT::State::End;
            }
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::SendToNOKBuffer:
        {
            //MANDA PARA O BUFFER DE NOK
            if(m_Channel < 12)
            {
               m_state = Test_FTInternalSourceVerify_1V8RT::State::SetChannel;
            }
            else
            {
                m_state = Test_FTInternalSourceVerify_1V8RT::State::End;
            }
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::End:
        {
            emit Signal_FTInternalSourceVerify_End();
            m_state = Test_FTInternalSourceVerify_1V8RT::State::Idle;
            return true;
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::Canceled:
        {
            m_state = Test_FTInternalSourceVerify_1V8RT::State::Idle;
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTInternalSourceVerify_1V8RT::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_state = Test_FTInternalSourceVerify_1V8RT::State::Start;
        }
        break;
    }
    return false;
}


void Test_FTInternalSourceVerify_1V8RT::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTInternalSourceVerify_1V8RT* device = static_cast<Test_FTInternalSourceVerify_1V8RT*>(instance);
    device->RxPackets.append(packet);
}

Test_FTInternalSourceVerify_1V8RT::channelResult Test_FTInternalSourceVerify_1V8RT::readReponse(FT_Prot_V2_Requests* m_request)
{
    channelResult _channelResut;
    int _offset = 1;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            qDebug() << "Resposta Recebida";

            _channelResut.channel = m_request->Response.Payload[0];

            _channelResut.voltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);

            qDebug() << "Canal"<< _channelResut.channel;
            qDebug() << "Tensão" << _channelResut.voltage;
        }
    }
    return _channelResut;
}

void Test_FTInternalSourceVerify_1V8RT::slot_CancelButtonClicked()
{
    m_state = Test_FTInternalSourceVerify_1V8RT::State::Canceled;
}
