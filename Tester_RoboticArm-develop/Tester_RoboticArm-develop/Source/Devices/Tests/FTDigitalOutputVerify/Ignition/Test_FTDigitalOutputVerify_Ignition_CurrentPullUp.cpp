#include "Test_FTDigitalOutputVerify_Ignition_CurrentPullUp.h"

Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::Test_FTDigitalOutputVerify_Ignition_CurrentPullUp(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                                     FT_Prot_V2_Comm* protocolECU,
                                                                                                     Process_Controller* processCtrl,
                                                                                                     FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                                     FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                                     QVector<TestResult *> &testResultList,
                                                                                                     TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Start),
    m_TimeStamp(0),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU),
    m_testResultList(testResultList),
    m_TestResultController(testResultController)
{
    m_Channel = 0;
    m_ChannelECU = 0;

    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    m_ECUConfig.outputCurrent = OFF;

    m_channelResult.resize(13);

    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(13);
    m_testResult.description.resize(13);

    testPass = true;
    m_configFinished = false;

    secondCurrent = false;
}

bool Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Start:
        {
            m_Channel = 0;
            m_ChannelECU = 0;
            qDebug() << "Iniciou Teste";
            emit sendMessageToTextBox("Iniciou o Teste do Resistor de PullUp de Corrente das Saídas de Ignição");
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit Signal_FTDigitalOutputVerify_Ignition_CurrentPullUp_Start();
            m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::ProtocolConfiguration;
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::ProtocolConfiguration:
        {
            //Configuração do tipo de saída
            if(outputType == "Injection")
            {
                m_testerConfig.outputType = Injection;
                m_ECUConfig.outputType = Injection;
            }
            else if (outputType == "Ignition")
            {
                m_testerConfig.outputType = Ignition;
                m_ECUConfig.outputType = Ignition;
            }
            else if (outputType == "HBridge")
            {
                m_testerConfig.outputType = HBridge;
                m_ECUConfig.outputType = HBridge;
            }

            //Configuração dos PullUps e PullDowns
            if(pullUpDn == "OFF")
            {
                m_testerConfig.pullUpDn = PU_PD_Low;
            }
            else if(pullUpDn == "PullUp ON")
            {
                m_testerConfig.pullUpDn = PU_High;
            }
            else if(pullUpDn == "PullDown ON")
            {
                m_testerConfig.pullUpDn = PD_High;
            }
            else if(pullUpDn == "PullUpDown ON")
            {
                m_testerConfig.pullUpDn = PU_PD_High;
            }

            //Configuração do tipo de carga
            if(loadType == "Resistive")
            {
                m_testerConfig.loadType = Resistive;
            }
            else if (loadType == "Capacitive")
            {
                m_testerConfig.loadType = Capacitive;
            }
            else if (loadType == "Inductive")
            {
                m_testerConfig.loadType = Inductive;
            }

            //Configuração da ponte H do testador
            if(testerHBState == "OFF")
            {
                m_testerConfig.testerHBState = OFF;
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
                    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Start;
                }
            }

            //Verifica se a configuração acabou pra poder seguir a máquina de estados
            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Output_Control);
                }
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendFirstCommand;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendFirstCommand:
        {
            m_Channel++;
            if(m_Channel <= numberOfChannels)
            {
                qDebug() << "Verificação geral de canais\n";
                qDebug() << "Solicitado Canal:"<< m_Channel;
                foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTOutputTestConfig(m_ProtDataTester, m_testerConfig.outputType, m_Channel, m_testerConfig.pullUpDn, m_testerConfig.loadType, m_testerConfig.testerHBState, &m_request); //Manda para a Placa C a configuração
                }
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::VerifyAllChannels;
            }
            else
            {
                m_Channel = 0;
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SetFirstCurrentECU;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::VerifyAllChannels:
        {
            if(m_request.isFinished)
            {
                m_channelResult[m_Channel] = readReponse(&m_request);
                if(m_channelResult[m_Channel].firstVoltage > lowerLimitNonAct && m_channelResult[m_Channel].firstVoltage < uperLimitNonAct)
                {
                    qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                }
                else
                {
                    qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                    m_errorCounter++;
                }
                if(m_errorCounter != 0)
                {
                    m_errorCounter = 0;
                    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::End;
                    testPass = false;
                }
                else
                {                    
                    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendFirstCommand;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SetFirstCurrentECU:
        {
            emit sendMessageToTextBox("Solicitando Acionamento do Canal "+QString::number(m_ChannelECU+1)+" de Ignição da VCU.");
//            m_ChannelECU++;
            m_ECUConfig.outputCurrent = FirstCurrent;
            if(m_ChannelECU <= numberOfChannels)
            {
                qDebug() << m_ChannelECU;
                m_protocolECU->Test_RequestDigitalOutputCurrent(m_ProtDataECU, m_ECUConfig.outputType, m_ECUConfig.outputCurrent, m_ChannelECU, &m_request);
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::WaitFirstCurrent;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::WaitFirstCurrent:
        {
            //Valida resposta da ECU informando o acionamento do canal
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    if (m_ID.FromStream(m_request.Response.Payload))
                    {
                        secondCurrent = true;
                        m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SetTesterChannel;
                    }
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SetSecondCurrentECU:
        {
            m_ECUConfig.outputCurrent = SecondCurrent;
            if(m_ChannelECU <= numberOfChannels)
            {
                qDebug() << m_ChannelECU;
                m_protocolECU->Test_RequestDigitalOutputCurrent(m_ProtDataECU, m_ECUConfig.outputType, m_ECUConfig.outputCurrent, m_ChannelECU, &m_request);
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::WaitSecondCurrent;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::WaitSecondCurrent:
        {
            //Valida resposta da ECU informando o acionamento do canal
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    if (m_ID.FromStream(m_request.Response.Payload))
                    {
                        secondCurrent = false;
                        m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SetTesterChannel;
                    }
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SetTesterChannel:
        {
            m_Channel++;
            if(m_Channel <= numberOfChannels)
            {
                qDebug() << "Acionamento de canais\n";
                qDebug() << "Solicitado Canal:"<< m_Channel;
                foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTOutputTestConfig(m_ProtDataTester, m_testerConfig.outputType, m_Channel, m_testerConfig.pullUpDn, m_testerConfig.loadType, m_testerConfig.testerHBState, &m_request); //Manda para a Placa C a configuração
                }
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::WriteVoltageBuffer;
            }
            else
            {
                qDebug() << "Acabaram os canais";
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::TurnOffECUChannel;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::WriteVoltageBuffer:
        {
            if (m_request.isFinished)
            {
                if(m_Channel < numberOfChannels && secondCurrent == true)
                {
                    m_channelResult[m_Channel] = readReponse(&m_request);
                    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SetSecondCurrentECU;
                }
                else if(m_Channel < numberOfChannels && secondCurrent == false)
                {
                    m_channelResult[m_Channel] = readReponse(&m_request);
                    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SetFirstCurrentECU;
                }
                else if(m_Channel == numberOfChannels && secondCurrent == false)
                {
                    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::ChannelValidation;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::ChannelValidation:
        {
            //Verifica se o canal solicitado foi acionado.
            if (m_request.isFinished)
            {
                if(m_channelResult[m_ChannelECU].firstVoltage == m_channelResult[m_ChannelECU].secondVoltage)
                {
                    qDebug() << "PullUp de Corrente Canal"<<m_channelResult[m_ChannelECU].channel<<"OK!";
                }
                else
                {
                    qDebug() << "PullUp de Corrente Canal"<<m_channelResult[m_ChannelECU].channel<<"com Problema!";
                    m_testResult.description[m_ChannelECU+1] = "Canal "+QString::number(m_channelResult[m_ChannelECU+1].channel)+"não leu teve as correntes iguais. "
                                                               "Primeiro Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU+1].firstVoltage)+
                                                               " Segundo Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU+1].secondVoltage);
                    m_errorCounter++;
                }
                m_Channel = 0;
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::TurnOffECUChannel;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::TurnOffECUChannel:
        {

            m_ECUConfig.outputCurrent = OFF;
            m_protocolECU->Test_RequestDigitalOutputCurrent(m_ProtDataECU, m_ECUConfig.outputType, m_ECUConfig.outputCurrent, m_ChannelECU, &m_request);
            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {
                m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Pass;
                m_ChannelECU++;
                //MANDA PARA O BUFFER DE OK
                if(m_ChannelECU < numberOfChannels)
                {
                   m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendFirstCommand;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Fail;
                m_ChannelECU++;
                //MANDA PARA O BUFFER DE OK
                if(m_ChannelECU < numberOfChannels)
                {
                   m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::SendFirstCommand;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::End:
        {
            if(testPass != false)
            {
                qDebug() << "                         ";
                qDebug() << "=============================================";
                qDebug() << "*********************************************";
                qDebug() << "Teste de PullUp de Corrente de Ignição APROVADO";
                qDebug() << "*********************************************";
                qDebug() << "=============================================";
                qDebug() << "                         ";
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de PullUp de Corrente das Saídas de Ignição APROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            else
            {
                qDebug() << "                          ";
                qDebug() << "==============================================";
                qDebug() << "**********************************************";
                qDebug() << "Teste de PullUp de Corrente de Ignição REPROVADO";
                qDebug() << "**********************************************";
                qDebug() << "==============================================";
                qDebug() << "                          ";
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de PullUp de Corrente das Saídas de Ignição REPROVADO");
                emit testStateUpdate(testState, groupName, name);

            }
            m_testResultList.append(&m_testResult);
            emit Signal_FTDigitalOutputVerify_Ignition_CurrentPullUp_End();
            m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Idle;
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Canceled:
        {
            m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTDigitalOutputVerify_Ignition_CurrentPullUp* device = static_cast<Test_FTDigitalOutputVerify_Ignition_CurrentPullUp*>(instance);
    device->RxPackets.append(packet);
}

Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::channelResult Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::readReponse(FT_Prot_V2_Requests* m_request)
{
    channelResult _channelResut;
    int _offset = 2;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            qDebug() << "Resposta Recebida";

            _channelResut.channel = m_request->Response.Payload[1];

            if(!secondCurrent)
            {
                _channelResut.firstVoltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);
            }
            else
            {
                _channelResut.secondVoltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);;
            }
            qDebug() << "Canal"<< _channelResut.channel;
            qDebug() << "Tensão 1" << _channelResut.firstVoltage;
            qDebug() << "Tensão 2" << _channelResut.secondVoltage;
        }
    }

    return _channelResut;
}

void Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::slot_CancelButtonClicked()
{
    m_state = Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::State::Canceled;
}
