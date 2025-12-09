#include "Test_FTDigitalOutputVerify_HBridge_TriStateDiode.h"

Test_FTDigitalOutputVerify_HBridge_TriStateDiode::Test_FTDigitalOutputVerify_HBridge_TriStateDiode(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                                   FT_Prot_V2_Comm* protocolECU,
                                                                                                   Process_Controller* processCtrl,
                                                                                                   FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                                   FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                                   QVector<TestResult*>& testResultList,
                                                                                                   TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Start),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU),
    m_TimeStamp(0),
    m_request(),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_testResultList(testResultList),
    m_TestResultController(testResultController)
{
    m_Channel = 0;
    m_ChannelECU = 0;

    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    //CONFIGURAÇÃO DA PLACA C
    m_ECUConfig.generalEnable = Enable;

    m_channelResult.resize(23);

    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(23);
    m_testResult.description.resize(23);

    testPass = true;
    m_configFinished = false;
}

bool Test_FTDigitalOutputVerify_HBridge_TriStateDiode::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Start:
        {
            emit Signal_FTDigitalOutputVerify_HBridge_TriStateDiode_Start();
            m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::ProtocolConfiguration;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::ProtocolConfiguration:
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
                m_ECUConfig.PWMFreq = 0xFF;
            }

            //Configuração do Duty Cicle do PWM da saída
            if(PWMDuty == "0xFF")
            {
                m_ECUConfig.PWMDuty = 0xFF;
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
                    m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Start;
                }
            }

            //Verifica se a configuração acabou pra poder seguir a máquina de estados
            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Output_Control);
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SetECUChannel;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SetECUChannel:
        {
            //Manda comando para a ECU
            emit sendMessageToTextBox("Solicitando acionamento a VCC do Canal "+QString::number(m_ChannelECU+1)+" de Ponte H da VCU.");
            m_ECUConfig.outputState = ON;
            m_ECUConfig.disableOthers = False;
            if(m_Channel <= numberOfChannels)
            {
                m_protocolECU->Test_RequestDigitalOutputAct(m_ProtDataECU, m_ECUConfig.outputType, m_ChannelECU, m_ECUConfig.outputState, m_ECUConfig.pullUpDn, m_ECUConfig.PWMFreq, m_ECUConfig.PWMDuty, m_ECUConfig.disableOthers, &m_request);
                m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::WaitECU;
            }
            else
            {
                m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::End;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::WaitECU:
        {
            //Espera a ECU responder um OK.
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    if (m_ID.FromStream(m_request.Response.Payload))
                    {
                        m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::DisableHBridge;
                    }
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::DisableHBridge:
        {
            m_ECUConfig.generalEnable = Disable;
            m_protocolECU->Test_RequestHBridgeEnable(m_ProtDataECU, m_ECUConfig.generalEnable, &m_request);
            m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::WaitECUDisable;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::WaitECUDisable:
        {
            //Espera a ECU responder um OK.
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    if (m_ID.FromStream(m_request.Response.Payload))
                    {
                        m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SetTesterChannel;
                    }
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SetTesterChannel:
        {
            m_Channel++;
            qDebug() << "Verificação geral de canais";
            qDebug() << "Solicitado Canal:"<< m_Channel;
            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTPeakVoltageConfig(m_ProtDataTester, m_testerConfig.outputType, m_Channel, m_testerConfig.loadType, &m_request);
            }
            m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::PeakDetection;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::PeakDetection:
        {
            //Valida resposta do testador
            if(m_request.isFinished)
            {
                m_channelResult[m_Channel] = readReponse(&m_request);
                if(m_channelResult[m_Channel].voltage < uperLimitAct)
                {
                    qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                }
                else
                {
                    qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                    m_testResult.description[m_ChannelECU+1] = "Canal "+QString::number(m_channelResult[m_Channel].channel)+" não leu o pico esperado."+
                                                               " Valor de Tensão Lido: "+QString::number(m_channelResult[m_Channel].voltage);
                    m_errorCounter++;
                }
                m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::TurnOffECUChannel;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::EnableHBridge:
        {
            m_ECUConfig.generalEnable = Enable;
            m_protocolECU->Test_RequestHBridgeEnable(m_ProtDataECU, m_ECUConfig.generalEnable, &m_request);
            m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::TurnOffECUChannel;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::TurnOffECUChannel:
        {
            if(m_request.isFinished)
            {
                //MANDAR DESACIONAR OS CANAIS
                m_ECUConfig.outputState = OFF;
                m_protocolECU->Test_RequestDigitalOutputAct(m_ProtDataECU, m_ECUConfig.outputType, m_ChannelECU, m_ECUConfig.outputState, m_ECUConfig.pullUpDn, m_ECUConfig.PWMFreq, m_ECUConfig.PWMDuty, m_ECUConfig.disableOthers, &m_request);

                if(m_errorCounter != 0)
                {
                    m_errorCounter = 0;
                    m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SendToNOKBuffer;
                    testPass = false;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SendToOKBuffer;
                }
            }
        }
        break;


        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Pass;
                m_ChannelECU++;
                if(m_ChannelECU < numberOfChannels)
                {
                   m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SetECUChannel;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Fail;
                m_ChannelECU++;
                if(m_ChannelECU < numberOfChannels)
                {
                   m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::SetECUChannel;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::End:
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
                emit sendMessageToTextBox("Teste de Diodo de Tri State das Saídas de Ponte H APROVADO");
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
                emit sendMessageToTextBox("Teste de Diodo de Tri State das Saídas de Ponte H REPROVADO");
                    emit testStateUpdate(testState, groupName, name);
            }
            m_testResultList.append(&m_testResult);
            emit Signal_FTDigitalOutputVerify_HBridge_TriStateDiode_End();
            m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Idle;
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Canceled:
        {
            m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTDigitalOutputVerify_HBridge_TriStateDiode::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTDigitalOutputVerify_HBridge_TriStateDiode* device = static_cast<Test_FTDigitalOutputVerify_HBridge_TriStateDiode*>(instance);
    device->RxPackets.append(packet);
}

Test_FTDigitalOutputVerify_HBridge_TriStateDiode::channelResult Test_FTDigitalOutputVerify_HBridge_TriStateDiode::readReponse(FT_Prot_V2_Requests* m_request)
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

void Test_FTDigitalOutputVerify_HBridge_TriStateDiode::slot_CancelButtonClicked()
{
    m_state = Test_FTDigitalOutputVerify_HBridge_TriStateDiode::State::Canceled;
}
