#include "Test_FTDigitalOutputVerify_HBridge_Act.h"

Test_FTDigitalOutputVerify_HBridge_Act::Test_FTDigitalOutputVerify_HBridge_Act(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                               FT_Prot_V2_Comm* protocolECU,
                                                                               Process_Controller* processCtrl,
                                                                               FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                               FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                               QVector<TestResult*>& testResultList,
                                                                               TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTDigitalOutputVerify_HBridge_Act::State::Start),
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

    m_ECUConfig.HBridgeState = Enable;

    m_channelResult.resize(23);

    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(23);
    m_testResult.description.resize(23);


    testPass = true;
    m_configFinished = false;
}

bool Test_FTDigitalOutputVerify_HBridge_Act::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTDigitalOutputVerify_HBridge_Act::State::Start:
        {           
            qDebug() << "Iniciou Teste";
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::ProtocolConfiguration;
            m_ChannelECU = 0;
            m_secondProgressBarValue = 0;
            emit Signal_FTDigitalOutputVerify_HBridge_Act_Start();
            emit sendMessageToTextBox("Iniciou o Teste de Acionamento e Curto-Circuito das Saídas de Ponte H");
            emit setSecondProgressBarValue(m_secondProgressBarValue);
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::ProtocolConfiguration:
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

            if(ECUPullUpDn == "OFF")
            {
                m_ECUConfig.pullUpDn = PU_PD_Low;
            }
            else if(ECUPullUpDn == "PullUp ON")
            {
                m_ECUConfig.pullUpDn = PU_High;
            }
            else if(ECUPullUpDn == "PullDown ON")
            {
                m_ECUConfig.pullUpDn = PD_High;
            }
            else if(ECUPullUpDn == "PullUpDown ON")
            {
                m_ECUConfig.pullUpDn = PU_PD_High;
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

            //Configuração da Frequencia do PWM da saída
            if(PWMFreq == "0xFF")
            {
                m_ECUConfig.PWMFreq = 0xFFFF;
            }

            //Configuração do Duty Cicle do PWM da saída
            if(PWMDuty == "0xFF")
            {
                m_ECUConfig.PWMDuty = 0xFFFF;
            }

            //Verificação pra ver se a ECU já entrou em modo de testes.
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
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::Start;
                }
            }

            //Verifica se a configuração acabou pra poder seguir a máquina de estados
            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Output_Control);
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::StartHBridge;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::StartHBridge:
        {
            m_ECUConfig.HBridgeState = Disable;
            m_protocolECU->Test_RequestHBridgeEnable(m_ProtDataECU, m_ECUConfig.HBridgeState, &m_request);
            m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::WaitStartHBridge;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::WaitStartHBridge:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SendFirstCommand;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::SendFirstCommand:
        {
            m_Channel++;
            if(m_Channel <= numberOfChannels)
            {
                foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTOutputTestConfig(m_ProtDataTester, m_testerConfig.outputType, m_Channel, m_testerConfig.pullUpDn, m_testerConfig.loadType, m_testerConfig.testerHBState, &m_request); //Manda para a Placa C a configuração
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::WaitTesterVerifyAllChannels;
            }
            else
            {
                m_Channel = 0;
                if(m_errorCounter != 0)
                {
                    qDebug() << "===================================";
                    qDebug() << "Verificação geral de canais Falhou.";
                    qDebug() << "===================================";
                    qDebug() << "                                   ";
                }
                else
                {
                    qDebug() << "===============================";
                    qDebug() << "Verificação geral de canais OK.";
                    qDebug() << "===============================";
                    qDebug() << "                               ";
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::EnableHBridge;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::WaitTesterVerifyAllChannels:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::VerifyAllChannels;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::VerifyAllChannels:
        {
            //Verifica todos os canais usando a função readAllChannels
            m_channelResult[m_Channel] = readReponse(&m_request);
            if(m_channelResult[m_Channel].voltage > uperLimitNonAct)
            {
                m_testResult.description[m_ChannelECU+1] = "Canal "+QString::number(m_channelResult[m_Channel].channel)+" fora do esperado na Verificação Geral. É esperado que esteja em VCC. "
                                                           "Valor de Tensão Lido: "+QString::number(m_channelResult[m_Channel].voltage);
                m_errorCounter++;
            }
            m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SendFirstCommand;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::EnableHBridge:
        {
            m_ECUConfig.HBridgeState = Enable;
            m_protocolECU->Test_RequestHBridgeEnable(m_ProtDataECU, m_ECUConfig.HBridgeState, &m_request);
            m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::WaitEnableHBridge;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::WaitEnableHBridge:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SetECUChannel;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::SetECUChannel:
        {
            m_ECUConfig.outputState = ON;
            m_ECUConfig.disableOthers = True;
            if(m_ChannelECU < numberOfChannels)
            {
                qDebug() << "                                                     ";
                qDebug() << "*****************************************************";
                qDebug() << "Inicio do teste do canal"<<m_ChannelECU+1<<"de Ponte H da VCU";
                qDebug() << "*****************************************************";
                qDebug() << "                                                     ";
                qDebug() << "Solicitado canal"<<m_ChannelECU+1<<"da VCU para High";
                emit sendMessageToTextBox("Solicitando acionamento a VCC do Canal "+QString::number(m_ChannelECU+1)+" de Ponte H da VCU.");
                m_protocolECU->Test_RequestDigitalOutputAct(m_ProtDataECU, m_ECUConfig.outputType, m_ChannelECU, m_ECUConfig.outputState, m_ECUConfig.pullUpDn, m_ECUConfig.PWMFreq, m_ECUConfig.PWMDuty, m_ECUConfig.disableOthers, &m_request);
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::WaitECU;
            }

        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::WaitECU:
        {
            //Valida resposta da ECU informando o acionamento do canal
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SetTesterChannel;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::SetTesterChannel:
        {
            m_Channel++;
            if(m_Channel <= numberOfChannels)
            {
                foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTOutputTestConfig(m_ProtDataTester, m_testerConfig.outputType, m_Channel, m_testerConfig.pullUpDn, m_testerConfig.loadType, m_testerConfig.testerHBState, &m_request); //Manda para a Placa C a configuração
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::WaitTester;
            }
            else
            {
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::ChannelValidation;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::WaitTester:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::ChannelValidation;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::ChannelValidation:
        {
            //Verifica se o canal solicitado foi acionado.
            if(m_Channel <= numberOfChannels)
            {
                m_channelResult[m_Channel] = readReponse(&m_request);
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SetTesterChannel;
            }
            else
            {
                if(m_ChannelECU % 2 == 0) //verifica se é par ou impar
                {
                    if(m_channelResult[m_ChannelECU+1].voltage > lowerLimitAct && m_channelResult[m_ChannelECU+1].voltage < uperLimitAct)
                    {
                        qDebug() << "                                                           ";
                        qDebug() << "***********************************************************";
                        qDebug() << "Resultado do canal"<<m_ChannelECU+1<<"da VCU acionado a VCC";
                        qDebug() << "***********************************************************";
                        qDebug() << "                                                           ";
                        qDebug() << "Tensão OK! Canal"<<m_channelResult[m_ChannelECU+1].channel<<"acionado a VCC corretamente";
                        qDebug() << "Valor de Tensão Lido:"<<m_channelResult[m_ChannelECU+1].voltage;
                        qDebug() << "                                                             ";
                    }
                    else
                    {
                        qDebug() << "                                                           ";
                        qDebug() << "***********************************************************";
                        qDebug() << "Resultado do canal"<<m_ChannelECU+1<<"da VCU acionado a VCC";
                        qDebug() << "***********************************************************";
                        qDebug() << "                                                           ";
                        qDebug() << "Canal"<<m_channelResult[m_ChannelECU+1].channel<<"não acionado a VCC.";
                        qDebug() << "Valor de Tensão Lido:"<<m_channelResult[m_ChannelECU+1].voltage;
                        qDebug() << "                                                           ";
                        m_testResult.description[m_ChannelECU+1] += " Canal "+QString::number(m_channelResult[m_ChannelECU+1].channel)+"não acionado a VCC. "
                                                                    "Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU+1].voltage);
                        m_errorCounter++;
                    }
                    if(m_channelResult[m_ChannelECU+2].voltage < uperLimitNonAct)
                    {
                        qDebug() << "                                                           ";
                        qDebug() << "***********************************************************";
                        qDebug() << "Resultado do canal"<<m_ChannelECU+2<<"da VCU acionado a Terra";
                        qDebug() << "***********************************************************";
                        qDebug() << "                                                           ";
                        qDebug() << "Tensão OK! Canal"<<m_channelResult[m_ChannelECU+2].channel<<"acionado a Terra corretamente";
                        qDebug() << "Valor de Tensão Lido:"<<m_channelResult[m_ChannelECU+2].voltage;
                        qDebug() << "                                                             ";
                    }
                    else
                    {
                        qDebug() << "                                                           ";
                        qDebug() << "***********************************************************";
                        qDebug() << "Resultado do canal"<<m_ChannelECU+2<<"da VCU acionado a Terra";
                        qDebug() << "***********************************************************";
                        qDebug() << "                                                           ";
                        qDebug() << "Canal"<<m_channelResult[m_ChannelECU+2].channel<<"não acionado a Terra.";
                        qDebug() << "Valor de Tensão Lido:"<<m_channelResult[m_ChannelECU+2].voltage;
                        qDebug() << "                                                           ";
                        m_testResult.description[m_ChannelECU+2] += " Canal "+QString::number(m_channelResult[m_ChannelECU+2].channel)+"não acionado a Terra. "
                                                                    "Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU+2].voltage);
                        m_errorCounter++;
                    }
                }
                else
                {
                    if(m_channelResult[m_ChannelECU+1].voltage > lowerLimitAct && m_channelResult[m_ChannelECU+1].voltage < uperLimitAct)
                    {
                        qDebug() << "                                                           ";
                        qDebug() << "***********************************************************";
                        qDebug() << "Resultado do canal"<<m_ChannelECU+1<<"da VCU acionado a VCC";
                        qDebug() << "***********************************************************";
                        qDebug() << "                                                           ";
                        qDebug() << "Tensão OK! Canal"<<m_channelResult[m_ChannelECU+1].channel<<"acionado a VCC corretamente";
                        qDebug() << "Valor de Tensão Lido:"<<m_channelResult[m_ChannelECU+1].voltage;
                        qDebug() << "                                                             ";
                    }
                    else
                    {
                        qDebug() << "                                                           ";
                        qDebug() << "***********************************************************";
                        qDebug() << "Resultado do canal"<<m_ChannelECU+1<<"da VCU acionado a VCC";
                        qDebug() << "***********************************************************";
                        qDebug() << "                                                           ";
                        qDebug() << "Canal"<<m_channelResult[m_ChannelECU+1].channel<<"não acionado a VCC.";
                        qDebug() << "Valor de Tensão Lido:"<<m_channelResult[m_ChannelECU+1].voltage;
                        qDebug() << "                                                           ";
                        m_testResult.description[m_ChannelECU+1] += " Canal "+QString::number(m_channelResult[m_ChannelECU+1].channel)+"não acionado a VCC. "
                                                                    " Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU+1].voltage);
                        m_errorCounter++;
                    }
                    if(m_channelResult[m_ChannelECU].voltage < uperLimitNonAct)
                    {
                        qDebug() << "                                                           ";
                        qDebug() << "***********************************************************";
                        qDebug() << "Resultado do canal"<<m_ChannelECU<<"da VCU acionado a Terra";
                        qDebug() << "***********************************************************";
                        qDebug() << "                                                           ";
                        qDebug() << "Tensão OK! Canal"<<m_channelResult[m_ChannelECU].channel<<"acionado a Terra corretamente";
                        qDebug() << "Valor de Tensão Lido:"<<m_channelResult[m_ChannelECU].voltage;
                        qDebug() << "                                                             ";
                    }
                    else
                    {
                        qDebug() << "                                                           ";
                        qDebug() << "***********************************************************";
                        qDebug() << "Resultado do canal"<<m_ChannelECU<<"da VCU acionado a Terra";
                        qDebug() << "***********************************************************";
                        qDebug() << "                                                           ";
                        qDebug() << "Canal"<<m_channelResult[m_ChannelECU].channel<<"não acionado a Terra.";
                        qDebug() << "Valor de Tensão Lido:"<<m_channelResult[m_ChannelECU].voltage;
                        qDebug() << "                                                           ";
                        m_testResult.description[m_ChannelECU] += " Canal "+QString::number(m_channelResult[m_ChannelECU].channel)+"não acionado a Terra. "
                                                                  " Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU].voltage);
                        m_errorCounter++;
                    }
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::ShortCircuitVerify;
            }
        }
        break;
                
        case Test_FTDigitalOutputVerify_HBridge_Act::State::ShortCircuitVerify:
        {
            for(int _channel = 1; _channel <= numberOfChannels; _channel++)
            {
                if(m_ChannelECU+1 != _channel)
                {
                    if(m_channelResult[_channel].voltage > uperLimitNonAct)
                    {
                        m_testResult.description[m_ChannelECU+1] += " Canal "+QString::number(m_channelResult[_channel].channel)+" em curto circuito com o canal "+QString::number(m_channelResult[m_ChannelECU+1].channel)+
                                                                    " Valor de Tensão Lido: "+QString::number(m_channelResult[_channel].voltage);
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
            m_Channel = 0;
            m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::DisableHBridge;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::DisableHBridge:
        {
            m_ECUConfig.HBridgeState = Disable;
            m_protocolECU->Test_RequestHBridgeEnable(m_ProtDataECU, m_ECUConfig.HBridgeState, &m_request);

            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                qDebug() << "                                             ";
                qDebug() << "*********************************************";
                qDebug() << "Resultado do canal"<<m_ChannelECU+1<<"da VCU";
                qDebug() << "********************************************";
                qDebug() << "                                                           ";
                qDebug() << "Canal"<<m_channelResult[m_ChannelECU+1].channel<<"com problema.";
                qDebug() << "                                                             ";
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {
                qDebug() << "                                             ";
                qDebug() << "*********************************************";
                qDebug() << "Resultado do canal"<<m_ChannelECU+1<<"da VCU";
                qDebug() << "********************************************";
                qDebug() << "                                                           ";
                qDebug() << "Canal"<<m_channelResult[m_ChannelECU+1].channel<<"OK";
                qDebug() << "                                                             ";
                m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                if(m_testResult.description[m_ChannelECU+1].isEmpty()) //verifica se o campo de descrição é vazio. Caso não seja, é pq o canal rodou anteriormente e não pode ser aprovado.
                {
                    m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Pass;
                }
                else
                {
                    m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Fail;
                }
                m_ChannelECU++;
                m_secondProgressBarValue = ((static_cast<float>(m_ChannelECU)/static_cast<float>(numberOfChannels))*100);
                emit setSecondProgressBarValue(m_secondProgressBarValue);
                if(m_ChannelECU < numberOfChannels)
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SendFirstCommand;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Fail;
                m_ChannelECU++;
                m_secondProgressBarValue = ((static_cast<float>(m_ChannelECU)/static_cast<float>(numberOfChannels))*100);
                emit setSecondProgressBarValue(m_secondProgressBarValue);
                if(m_ChannelECU < numberOfChannels)
                {                   
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::SendFirstCommand;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::End:
        {
            if(testPass)
            {
                qDebug() << "                         ";
                qDebug() << "=========================";
                qDebug() << "*************************";
                qDebug() << "Teste de Ponte H APROVADO";
                qDebug() << "*************************";
                qDebug() << "=========================";
                qDebug() << "                         ";
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de Acionamento e Curto-Circuito das Saídas de Ponte H APROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            else
            {
                qDebug() << "                          ";
                qDebug() << "==========================";
                qDebug() << "**************************";
                qDebug() << "Teste de Ponte H REPROVADO";
                qDebug() << "**************************";
                qDebug() << "==========================";
                qDebug() << "                          ";
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de Acionamento e Curto-Circuito das Saídas de Ponte H REPROVADO");
                emit testStateUpdate(testState, groupName, name);
            }           
            m_TestResultController->sendResultToDatabase(&m_testResult);

            m_testResultList.append(&m_testResult);
            emit Signal_FTDigitalOutputVerify_HBridge_Act_End();
            m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::Idle;
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::Canceled:
        {
            m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_Act::State::Idle:
        {
            m_testResult.group.clear();
            m_testResult.name.clear();
            m_testResult.lote.clear();
            m_testResult.serie.clear();
            m_testResult.testerId.clear();
            m_testResult.description.clear();
            m_testResult.description.resize(23);
            testState = NotTested;
            testPass = true;
            m_configFinished = false;            
            m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::Start;            
        }
        break;
    }
    return false;
}

void Test_FTDigitalOutputVerify_HBridge_Act::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTDigitalOutputVerify_HBridge_Act* device = static_cast<Test_FTDigitalOutputVerify_HBridge_Act*>(instance);
    device->RxPackets.append(packet);
}

Test_FTDigitalOutputVerify_HBridge_Act::channelResult Test_FTDigitalOutputVerify_HBridge_Act::readReponse(FT_Prot_V2_Requests* m_request)
{
    channelResult _channelResut;
    int _offset = 2;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            _channelResut.channel = m_request->Response.Payload[1];

            _channelResut.voltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);
        }
    }

    return _channelResut;
}

void Test_FTDigitalOutputVerify_HBridge_Act::slot_CancelButtonClicked()
{
    m_state = Test_FTDigitalOutputVerify_HBridge_Act::State::Canceled;
}
