#include "Test_FTInputVerify_ShortVerify.h"

Test_FTInputVerify_ShortVerify::Test_FTInputVerify_ShortVerify(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                               FT_Prot_V2_Comm* protocolECU,
                                                               Process_Controller* processCtrl,
                                                               FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                               FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                               QVector<TestResult*>& testResultList,
                                                               TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTInputVerify_ShortVerify::State::Start),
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
    m_ChannelECU = 0;

    m_Channel = 0;

    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    testPass = true;

    m_configFinished = false;

    m_VCUtestResponse.resize(37);

    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(37);
    m_testResult.description.resize(37);
}

bool Test_FTInputVerify_ShortVerify::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTInputVerify_ShortVerify::State::Start:
        {
            qDebug() << "Iniciou Teste";
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            m_state = Test_FTInputVerify_ShortVerify::State::ProtocolConfiguration;
            m_Channel = 0;
            m_secondProgressBarValue = 0;
            emit Signal_FTInputVerify_SortVerify_Start();
            emit sendMessageToTextBox("Iniciou o Teste de Verificação Geral das Entradas Brancas");
            emit setSecondProgressBarValue(m_secondProgressBarValue);
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::ProtocolConfiguration:
        {
            if(measureType == "Tensão")
            {
                m_ECUConfig.measureType = Voltage;
            }
            else if(measureType == "Frequência")
            {
                m_ECUConfig.measureType = Frequency;
            }

            //Configuração dos PullUps e PullDowns
            if(pullUpDn == "OFF")
            {
                m_ECUConfig.pullUpDn = PU_PD_Low;
            }
            else if(pullUpDn == "PullUp ON")
            {
                m_ECUConfig.pullUpDn = PU_High;
            }
            else if(pullUpDn == "PullDown ON")
            {
                m_ECUConfig.pullUpDn = PD_High;
            }
            else if(pullUpDn == "PullUpDown ON")
            {
                m_ECUConfig.pullUpDn = PU_PD_High;
            }

//            if(m_request.isFinished)
//            {
//                if(!m_request.haveError)
//                {
//                    m_testResult.group = groupName;
//                    m_testResult.name = name;
//                    m_testResult.lote = lote;
//                    m_testResult.serie = serie;
//                    m_testResult.testerId = testerId;
//                    m_configFinished = true;
//                }
//                else
//                {
//                    m_state = Test_FTInputVerify_ShortVerify::State::Start;
//                }
//            }

            m_configFinished = true;

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTInputVerify_ShortVerify::State::SetTesterChannel;
            }
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::SetTesterChannel:
        {
            m_testerConfig.voltage = V_2V5;
            if(m_Channel <= numberOfChannels)
            {
                qDebug() << "                                                     ";
                qDebug() << "*****************************************************";
                qDebug() << "Inicio do teste do canal"<<m_Channel+1<<"de Entrada Branca da VCU";
                qDebug() << "*****************************************************";
                qDebug() << "                                                     ";
                qDebug() << "Solicitado leitura do canal"<<m_Channel+1<<"da VCU";
                emit sendMessageToTextBox("Solicitando Leitura da Entrada Branca "+QString::number(m_Channel+1)+" da VCU.");
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTVoltageInputConfig(m_ProtDataTester, m_Channel, m_testerConfig.voltage, &m_request);
                }
                m_state = Test_FTInputVerify_ShortVerify::State::WaitTester;
            }
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::WaitTester:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_Channel++;
                    m_state = Test_FTInputVerify_ShortVerify::State::SetTesterChannel;
//                    m_state = Test_FTInputVerify_ShortVerify::State::SetVCUChannel;
                }
                else
                {
                    m_state = Test_FTInputVerify_ShortVerify::State::SetTesterChannel;
                }
            }
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::SetVCUChannel:
        {
            m_protocolECU->Test_RequestInputData(m_ProtDataECU, (uint16_t)m_ChannelECU, m_ECUConfig.measureType, m_ECUConfig.pullUpDn, &m_request);
            m_state = Test_FTInputVerify_ShortVerify::State::WaitVCU;
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::WaitVCU:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTInputVerify_ShortVerify::State::ChannelValidation;
                }
                else
                {
                    m_state = Test_FTInputVerify_ShortVerify::State::SetVCUChannel;
                }
            }
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::ChannelValidation:
        {
            if(m_ChannelECU <= numberOfChannels)
            {
                m_VCUtestResponse[m_ChannelECU] = readReponse(&m_request);
                m_ChannelECU++;
                m_state = Test_FTInputVerify_ShortVerify::State::SetVCUChannel;
            }
            else
            {
                if(m_VCUtestResponse[m_Channel].voltage > lowerLimitAct && m_VCUtestResponse[m_Channel].voltage < uperLimitAct) //a tensão deve ser próxima a zero
                {
                    qDebug() << "Canal OK! Canal"<< m_VCUtestResponse[m_Channel].channel<<"leu a tensão corretamente";
                    qDebug() << "Valor de Tensão Lido pela VCU:"<<m_VCUtestResponse[m_Channel].voltage;
                }
                else
                {
                    qDebug() << "Canal COM PROBLEMA! Canal"<< m_VCUtestResponse[m_Channel].channel<<"NÃO leu a tensão corretamente";
                    qDebug() << "Valor de Tensão Lido pela VCU:"<<m_VCUtestResponse[m_Channel].voltage;
                    m_testResult.description[m_Channel] = "Canal "+QString::number(m_VCUtestResponse[m_Channel].channel)+" fora do esperado na Verificação Geral. É esperado que leia 2,5V. "
                                                          "Valor de Tensão Lido: "+QString::number(m_VCUtestResponse[m_Channel].voltage);
                    m_errorCounter++;
                }                
                m_state = Test_FTInputVerify_ShortVerify::State::ShortCircuitVerify;
            }
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::ShortCircuitVerify:
        {
            qDebug() << "                       ";
            qDebug() << "***********************";
            qDebug() << "Teste de curto circuito";
            qDebug() << "***********************";
            qDebug() << "                       ";
            for(int _channel = 0; _channel <= numberOfChannels; _channel++)
            {
                if(m_Channel != _channel)
                {
                    if(m_VCUtestResponse[_channel].voltage < uperLimitNonAct)
                    {
//                        qDebug() << "Canal"<<m_VCUtestResponse[_channel].channel<<"OK.";
//                        qDebug() << "Valor de Tensão Lido no Canal"<<m_VCUtestResponse[_channel].channel<<":"<<m_VCUtestResponse[_channel].voltage;
//                        qDebug() << "              ";
                    }
                    else
                    {
//                        qDebug() << "Canal"<<m_VCUtestResponse[_channel].channel<<"em curto circuito com o canal"<<m_VCUtestResponse[m_ChannelECU].channel;
//                        qDebug() << "Valor de Tensão Lido no Canal"<<m_VCUtestResponse[_channel].channel<<":"<<m_VCUtestResponse[_channel].voltage;
//                        qDebug() << "              ";
                        m_testResult.description[m_Channel] += " Canal "+QString::number(m_VCUtestResponse[_channel].channel+1)+" em curto circuito com o canal "+QString::number(m_VCUtestResponse[m_Channel].channel+1)+
                                                               " Valor de Tensão Lido: "+QString::number(m_VCUtestResponse[_channel].voltage);
                        m_errorCounter++;
                    }
                }
            }
            if(m_errorCounter != 0)
            {
                qDebug() << "======================";
                qDebug() << "Teste de Curto Falhou.";
                qDebug() << "======================";
                qDebug() << "                      ";
            }
            else
            {
                qDebug() << "========================";
                qDebug() << "Teste de Curto Aprovado.";
                qDebug() << "========================";
                qDebug() << "                        ";
            }
            m_ChannelECU = 0;
            m_state = Test_FTInputVerify_ShortVerify::State::TurnOFFTesterChannel;
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::TurnOFFTesterChannel:
        {
            m_testerConfig.voltage = V_0V;
            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTVoltageInputConfig(m_ProtDataTester, m_Channel, m_testerConfig.voltage, &m_request);
            }
            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTInputVerify_ShortVerify::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {
                m_state = Test_FTInputVerify_ShortVerify::State::SendToOKBuffer;                
            }
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_Channel] = TestResult::Pass;
                qDebug() << "======================";
                qDebug() << "Canal"<<m_Channel+1<<"APROVADO";
                qDebug() << "======================";
                qDebug() << "                      ";
                m_Channel++;
                m_secondProgressBarValue = ((static_cast<float>(m_Channel)/static_cast<float>(numberOfChannels))*100);
                emit setSecondProgressBarValue(m_secondProgressBarValue);
                if(m_Channel <= numberOfChannels)
                {
                    m_state = Test_FTInputVerify_ShortVerify::State::SetTesterChannel;
                }
                else
                {
                    m_state = Test_FTInputVerify_ShortVerify::State::End;
                }
            }
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_Channel] = TestResult::Fail;
                qDebug() << "======================";
                qDebug() << "Canal"<<m_Channel+1<<"REPROVADO";
                qDebug() << "======================";
                qDebug() << "                      ";
                m_Channel++;
                m_secondProgressBarValue = ((static_cast<float>(m_Channel)/static_cast<float>(numberOfChannels))*100);
                emit setSecondProgressBarValue(m_secondProgressBarValue);
                if(m_Channel <= numberOfChannels)
                {
                    m_state = Test_FTInputVerify_ShortVerify::State::SetTesterChannel;
                }
                else
                {
                    m_state = Test_FTInputVerify_ShortVerify::State::End;
                }
            }
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::End:
        {
            if(testPass)
            {
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de Verificação Geral das Entradas Brancas APROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            else
            {
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de Verificação Geral das Entradas Brancas REPROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            m_TestResultController->sendResultToDatabase(&m_testResult);

            m_testResultList.append(&m_testResult);
            emit Signal_FTInputVerify_SortVerify_End();
            m_state = Test_FTInputVerify_ShortVerify::State::Idle;
            return true;
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::Canceled:
        {
            m_state = Test_FTInputVerify_ShortVerify::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTInputVerify_ShortVerify::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTInputVerify_ShortVerify::State::Start;
        }
        break;
    }
    return false;
}


void Test_FTInputVerify_ShortVerify::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTInputVerify_ShortVerify* device = static_cast<Test_FTInputVerify_ShortVerify*>(instance);
    device->RxPackets.append(packet);
}

Test_FTInputVerify_ShortVerify::VCUtestResponse Test_FTInputVerify_ShortVerify::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUResponse;
    int _offset = 0;
    int _voltageOffset = 3;

    if (!m_request->haveError)
    {
            if (m_ID.FromStream(m_request->Response.Payload))
            {
                _VCUResponse.channel = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);
                _VCUResponse.measureType = m_request->Response.Payload[2];
                _VCUResponse.voltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _voltageOffset);
//                _VCUResponse.result = m_request->Response.Payload[7];
            }
    }
    return _VCUResponse;
}

void Test_FTInputVerify_ShortVerify::slot_CancelButtonClicked()
{
    m_state = Test_FTInputVerify_ShortVerify::State::Canceled;
}


