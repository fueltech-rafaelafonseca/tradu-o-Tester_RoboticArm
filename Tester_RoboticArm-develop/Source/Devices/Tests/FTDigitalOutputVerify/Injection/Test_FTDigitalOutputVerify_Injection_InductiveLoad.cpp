#include "Test_FTDigitalOutputVerify_Injection_InductiveLoad.h"

Test_FTDigitalOutputVerify_Injection_InductiveLoad::Test_FTDigitalOutputVerify_Injection_InductiveLoad(/*FT_Prot_V2_Comm* protocolTester,*/
                                                                                                       QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                                       FT_Prot_V2_Comm* protocolECU,
                                                                                                       Process_Controller* processCtrl,
                                                                                                       FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                                       FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                                       QVector<TestResult*>& testResultList,
                                                                                                       TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Start),
    m_protocolECU(protocolECU),
    m_TimeStamp(0),
    m_request(),
    m_processCtrl(processCtrl),
    m_protocolTesterVector(protocolTesterVec),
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

    m_channelResult.resize(17);

    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(17);
    m_testResult.description.resize(17);

    testPass = true;
    m_configFinished = false;

}

bool Test_FTDigitalOutputVerify_Injection_InductiveLoad::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Start:
        {
            m_Channel = 0;
            m_ChannelECU = 0;
            qDebug() << "Iniciou Teste";
            emit sendMessageToTextBox("Iniciou o Teste de Carga Indutiva das Saídas de Injeção");
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit Signal_FTDigitalOutputVerify_Injection_InductiveLoad_Start();
            m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::ProtocolConfiguration;
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::ProtocolConfiguration:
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
                    m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Start;
                }
            }

            //Verifica se a configuração acabou pra poder seguir a máquina de estados
            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Output_Control);
                }
                m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SetECUChannel;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SetECUChannel:
        {
            emit sendMessageToTextBox("Solicitando Acionamento da Carga Indutiva com o Canal "+QString::number(m_ChannelECU+1)+" de Injeção da VCU.");
            //Manda comando para a ECU
            m_Channel++;
            m_ECUConfig.outputState = ON;
            if(m_Channel <= numberOfChannels)
            {
                m_protocolECU->Test_RequestDigitalOutputAct(m_ProtDataECU, m_ECUConfig.outputType, m_ChannelECU, m_ECUConfig.outputState, m_ECUConfig.pullUpDn, m_ECUConfig.PWMFreq, m_ECUConfig.PWMDuty, m_ECUConfig.disableOthers, &m_request);
                m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::WaitECU;
            }
            else
            {
                m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::End;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::WaitECU:
        {
            //Espera a ECU responder um OK.
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    if (m_ID.FromStream(m_request.Response.Payload))
                    {
                        m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SetTesterChannel;
                    }
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SetTesterChannel:
        {
            qDebug() << "Verificação geral de canais";
            qDebug() << "Solicitado Canal:"<< m_Channel;
            foreach (FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTPeakVoltageConfig(m_ProtDataTester, m_testerConfig.outputType, m_Channel, m_testerConfig.loadType, &m_request);
            }
            m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::PeakDetection;
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::PeakDetection:
        {
            //Valida resposta do testador
            if(m_request.isFinished)
            {
                m_channelResult[m_Channel] = readReponse(&m_request);
                if(m_channelResult[m_Channel].voltage > lowerLimitNonAct && m_channelResult[m_Channel].voltage < uperLimitNonAct)
                {
                    qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" OK!";
                }
                else
                {
                    qDebug() << "Canal "<<m_channelResult[m_Channel].channel<<" fora do esperado.";
                    m_testResult.description[m_ChannelECU+1] = "Canal "+QString::number(m_channelResult[m_ChannelECU+1].channel)+"não teve o pico de tensão esperado. "
                                                               "Valor de Tensão Lido: "+QString::number(m_channelResult[m_ChannelECU+1].voltage);
                    m_errorCounter++;
                }
                m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::TurnOffECUChannel;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::TurnOffECUChannel:
        {
            m_ECUConfig.outputState = OFF;
            m_protocolECU->Test_RequestDigitalOutputAct(m_ProtDataECU, m_ECUConfig.outputType, m_ChannelECU, m_ECUConfig.outputState, m_ECUConfig.pullUpDn, m_ECUConfig.PWMFreq, m_ECUConfig.PWMDuty, m_ECUConfig.disableOthers, &m_request);

            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {                
                m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Pass;
                m_ChannelECU++;
                if(m_Channel < numberOfChannels)
                {
                   m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SetECUChannel;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_ChannelECU+1] = TestResult::Fail;
                m_ChannelECU++;
                if(m_Channel < numberOfChannels)
                {
                   m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::SetECUChannel;
                }
                else
                {
                    m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::End;
                }
            }
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::End:
        {
            if(testPass != false)
            {
                qDebug() << "                         ";
                qDebug() << "=============================================";
                qDebug() << "*********************************************";
                qDebug() << "Teste de Carga Indutiva de Injeção APROVADO";
                qDebug() << "*********************************************";
                qDebug() << "=============================================";
                qDebug() << "                         ";
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de Acionamento de Carga Indutiva das Saídas de Injeção APROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            else
            {
                qDebug() << "                          ";
                qDebug() << "==============================================";
                qDebug() << "**********************************************";
                qDebug() << "Teste de Carga Indutiva de Injeção REPROVADO";
                qDebug() << "**********************************************";
                qDebug() << "==============================================";
                qDebug() << "                          ";
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de Acionamento de Carga Indutiva das Saídas de Injeção REPROVADO");
                emit testStateUpdate(testState, groupName, name);

            }
            m_testResultList.append(&m_testResult);
            emit Signal_FTDigitalOutputVerify_Injection_InductiveLoad_End();
            m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Idle;
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Canceled:
        {
            m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Start;
        }
        break;
    }
    return false;
}


void Test_FTDigitalOutputVerify_Injection_InductiveLoad::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTDigitalOutputVerify_Injection_InductiveLoad* device = static_cast<Test_FTDigitalOutputVerify_Injection_InductiveLoad*>(instance);
    device->RxPackets.append(packet);
}

Test_FTDigitalOutputVerify_Injection_InductiveLoad::channelResult Test_FTDigitalOutputVerify_Injection_InductiveLoad::readReponse(FT_Prot_V2_Requests* m_request)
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

void Test_FTDigitalOutputVerify_Injection_InductiveLoad::slot_CancelButtonClicked()
{
    m_state = Test_FTDigitalOutputVerify_Injection_InductiveLoad::State::Canceled;
}
