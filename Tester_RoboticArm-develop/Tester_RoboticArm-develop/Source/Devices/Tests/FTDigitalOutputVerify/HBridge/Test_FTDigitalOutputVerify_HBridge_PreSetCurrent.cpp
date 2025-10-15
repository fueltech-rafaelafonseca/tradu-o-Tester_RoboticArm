#include "Test_FTDigitalOutputVerify_HBridge_PreSetCurrent.h"

Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::Test_FTDigitalOutputVerify_HBridge_PreSetCurrent(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                                   FT_Prot_V2_Comm* protocolECU,
                                                                                                   Process_Controller* processCtrl,
                                                                                                   FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                                   FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                                   QVector<TestResult *> &testResultList,
                                                                                                   TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Start),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU),
    m_TimeStamp(0),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_testResultList(testResultList),
    m_TestResultController(testResultController)
{
    m_Channel = 0;
    m_ChannelECU = 22;

    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    m_ECUConfig.outputCurrent = OFF;

    m_channelResult.resize(23);

    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(23);
    m_testResult.description.resize(23);

    testPass = true;
    m_configFinished = false;

    secondCurrent = false;
}

bool Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Start:
        {
            emit Signal_FTDigitalOutputVerify_HBridge_PreSetCurrent_Start();
            m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::ProtocolConfiguration;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::ProtocolConfiguration:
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
            else if(testerHBState == "ON")
            {
                m_testerConfig.testerHBState = ON;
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
                    m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Start;
                }
            }

            //Verifica se a configuração acabou pra poder seguir a máquina de estados
            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Output_Control);
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetFirstCurrentECU;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetFirstCurrentECU:
        {
            emit sendMessageToTextBox("Solicitando Acionamento do Canal "+QString::number(m_ChannelECU+1)+" de Ponte H da VCU.");
            m_ECUConfig.outputCurrent = FirstCurrent;
            if(m_ChannelECU <= numberOfChannels)
            {
                qDebug() << m_ChannelECU;
                m_protocolECU->Test_RequestDigitalOutputCurrent(m_ProtDataECU, m_ECUConfig.outputType, m_ECUConfig.outputCurrent, m_ChannelECU, &m_request);
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::WaitFirstCurrent;
            }
        }
        break;


        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::WaitFirstCurrent:
        {
            //Valida resposta da ECU informando o acionamento do canal
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    if (m_ID.FromStream(m_request.Response.Payload))
                    {
                        secondCurrent = true;
                        m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetTesterChannel;
                    }
                }
            }
        }
        break;


        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetSecondCurrentECU:
        {
            m_ChannelECU++;
            m_ECUConfig.outputCurrent = SecondCurrent;
            if(m_ChannelECU <= numberOfChannels)
            {
                qDebug() << m_ChannelECU;
                m_protocolECU->Test_RequestDigitalOutputCurrent(m_ProtDataECU, m_ECUConfig.outputType, m_ECUConfig.outputCurrent, m_ChannelECU, &m_request);
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::WaitSecondCurrent;
            }
        }
        break;


        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::WaitSecondCurrent:
        {
            //Valida resposta da ECU informando o acionamento do canal
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    if (m_ID.FromStream(m_request.Response.Payload))
                    {
                        secondCurrent = false;
                        m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetTesterChannel;
                    }
                }
            }
        }
        break;


        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetTesterChannel:
        {
            m_Channel++;
            if(m_Channel <= numberOfChannels && secondCurrent == true)
            {
                qDebug() << "Acionamento de canais\n";
                qDebug() << "Solicitado Canal:"<< m_Channel;
                foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTOutputTestConfig(m_ProtDataTester, m_testerConfig.outputType, m_Channel, m_testerConfig.pullUpDn, m_testerConfig.loadType, m_testerConfig.testerHBState, &m_request); //Manda para a Placa C a configuração
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::ChannelValidationFirstCurrent;
            }
            else if(m_Channel <= numberOfChannels && secondCurrent == false)
            {
                qDebug() << "Acionamento de canais\n";
                qDebug() << "Solicitado Canal:"<< m_Channel;
                foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTOutputTestConfig(m_ProtDataTester, m_testerConfig.outputType, m_Channel, m_testerConfig.pullUpDn, m_testerConfig.loadType, m_testerConfig.testerHBState, &m_request); //Manda para a Placa C a configuração
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::ChannelValidationSecondCurrent;
            }
            else
            {
                qDebug() << "Acabaram os canais";
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::TurnOffECUChannel;
            }
        }
        break;


        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::ChannelValidationFirstCurrent:
        {
            //Verifica se o canal solicitado foi acionado.
            if (m_request.isFinished)
            {
                if(m_channelResult[m_ChannelECU].voltage == uperLimitAct) //Verificar qual tensão que deve ser lida
                {
                    qDebug() << "Canal"<< m_channelResult[m_ChannelECU].channel<<"Não Entrou em Proteção com 10 A";
                }
                else
                {
                    qDebug() << "Canal"<< m_channelResult[m_ChannelECU].channel<<"com Problema! Entrou em Proteção com 10 A";
                    m_testResult.description[m_ChannelECU+1] = "Canal "+QString::number(m_channelResult[m_ChannelECU+1].channel)+"não entrou em proteção com 10 A. "
                                                               "Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU+1].voltage);
                    m_errorCounter++;
                }
                m_Channel = 0;
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetSecondCurrentECU;
            }
        }
        break;


        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::ChannelValidationSecondCurrent:
        {
            //Verifica se o canal solicitado foi acionado.
            if (m_request.isFinished)
            {
                if(m_channelResult[m_ChannelECU].voltage == uperLimitAct) //Verificar qual tensão que deve ser lida
                {
                    qDebug() << "Canal"<< m_channelResult[m_ChannelECU].channel<<"Entrou em Proteção com 5 A";
                }
                else
                {
                    qDebug() << "Canal"<< m_channelResult[m_ChannelECU].channel<<"com Problema! Não Entrou em Proteção com 5 A";
                    m_testResult.description[m_ChannelECU+1] = "Canal "+QString::number(m_channelResult[m_ChannelECU+1].channel)+"não entrou em proteção com 5 A. "
                                                               "Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU+1].voltage);
                    m_errorCounter++;
                }
                m_Channel = 0;
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::TurnOffECUChannel;
            }
        }
        break;


        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::TurnOffECUChannel:
        {

            m_ECUConfig.outputCurrent = OFF;
            m_protocolECU->Test_RequestDigitalOutputCurrent(m_ProtDataECU, m_ECUConfig.outputType, m_ECUConfig.outputCurrent, m_ChannelECU, &m_request);
            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {
                m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Pass;
                m_ChannelECU++;
                //MANDA PARA O BUFFER DE OK
                if(m_ChannelECU <= numberOfChannels)
                {
                   m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetFirstCurrentECU;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Fail;
                m_ChannelECU++;
                //MANDA PARA O BUFFER DE OK
                if(m_ChannelECU <= numberOfChannels)
                {
                   m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::SetFirstCurrentECU;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::End:
        {
            if(testPass != false)
            {
                qDebug() << "                         ";
                qDebug() << "=============================================";
                qDebug() << "*********************************************";
                qDebug() << "Teste de Corrente Pré Setada das Saídas de Ponte H REPROVADO";
                qDebug() << "*********************************************";
                qDebug() << "=============================================";
                qDebug() << "                         ";
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de Corrente Pré Setada das Saídas de Ponte H REPROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            else
            {
                qDebug() << "                          ";
                qDebug() << "==============================================";
                qDebug() << "**********************************************";
                qDebug() << "Teste de Corrente Pré Setada das Saídas de Ponte H REPROVADO";
                qDebug() << "**********************************************";
                qDebug() << "==============================================";
                qDebug() << "                          ";
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de Corrente Pré Setada das Saídas de Ponte H REPROVADO");
                emit testStateUpdate(testState, groupName, name);

            }
            m_testResultList.append(&m_testResult);
            emit Signal_FTDigitalOutputVerify_HBridge_PreSetCurrent_End();
            m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Idle;
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Canceled:
        {
            m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }

        case Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTDigitalOutputVerify_HBridge_PreSetCurrent* device = static_cast<Test_FTDigitalOutputVerify_HBridge_PreSetCurrent*>(instance);
    device->RxPackets.append(packet);
}

Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::channelResult Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::readReponse(FT_Prot_V2_Requests* m_request)
{
    channelResult _channelResut;
    int _offset = 2;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            qDebug() << "Resposta Recebida";

            _channelResut.channel = m_request->Response.Payload[1];

            _channelResut.voltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);;

            qDebug() << "Canal"<< _channelResut.channel;
            qDebug() << "Tensão" << _channelResut.voltage;
        }
    }

    return _channelResut;
}

void Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::slot_CancelButtonClicked()
{
    m_state = Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::State::Canceled;
}
