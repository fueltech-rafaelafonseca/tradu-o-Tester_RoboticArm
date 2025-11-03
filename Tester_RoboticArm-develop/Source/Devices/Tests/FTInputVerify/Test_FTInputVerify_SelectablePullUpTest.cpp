#include "Test_FTInputVerify_SelectablePullUpTest.h"

Test_FTInputVerify_SelectablePullUpTest::Test_FTInputVerify_SelectablePullUpTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                 FT_Prot_V2_Comm* protocolECU,
                                                                                 Process_Controller* processCtrl,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                 QVector<TestResult*>& testResultList,
                                                                                 TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTInputVerify_SelectablePullUpTest::State::Start),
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

bool Test_FTInputVerify_SelectablePullUpTest::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTInputVerify_SelectablePullUpTest::State::Start:
        {
            qDebug() << "Iniciou Teste";
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            m_state = Test_FTInputVerify_SelectablePullUpTest::State::ProtocolConfiguration;
            m_Channel = 1;
            m_secondProgressBarValue = 0;
            emit Signal_FTInputVerify_SignalBand_Start();
            emit sendMessageToTextBox("Iniciou o Teste de PullUp Selecionável das Entradas Brancas");
            emit setSecondProgressBarValue(m_secondProgressBarValue);
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::ProtocolConfiguration:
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
                    m_state = Test_FTInputVerify_SelectablePullUpTest::State::Start;
                }
            }

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTInputVerify_SelectablePullUpTest::State::SendInfoToVCU;
            }
        }
        break;


        case Test_FTInputVerify_SelectablePullUpTest::State::SendInfoToVCU:
        {
            m_protocolECU->Test_RequestInputData(m_ProtDataECU, m_ChannelECU, m_ECUConfig.measureType, m_ECUConfig.pullUpDn, &m_request);
            m_state = Test_FTInputVerify_SelectablePullUpTest::State::WaitVCU;
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::WaitVCU:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTInputVerify_SelectablePullUpTest::State::SetTesterChannel;
                }
            }
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::SetTesterChannel:
        {
            m_testerConfig.voltage = V_0V;
            if(m_Channel <= numberOfChannels)
            {
                qDebug() << "                                                     ";
                qDebug() << "*****************************************************";
                qDebug() << "Inicio do teste do canal"<<m_Channel<<"de Entrada Branca da VCU";
                qDebug() << "*****************************************************";
                qDebug() << "                                                     ";
                qDebug() << "Solicitado leitura do canal"<<m_Channel<<"da VCU";
                emit sendMessageToTextBox("Solicitando Leitura da Entrada Branca "+QString::number(m_Channel)+" da VCU.");
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTVoltageInputConfig(m_ProtDataTester, m_Channel, m_testerConfig.voltage, &m_request);
                }
                m_state = Test_FTInputVerify_SelectablePullUpTest::State::WaitTester;
            }
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::WaitTester:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTInputVerify_SelectablePullUpTest::State::ChannelValidation;
                }
            }
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::ChannelValidation:
        {
            if(m_VCUtestResponse[m_ChannelECU].voltage > lowerLimitAct && m_VCUtestResponse[m_ChannelECU].voltage < uperLimitAct) //a tensão deve ser próxima a zero
            {
                qDebug() << "Canal OK! Canal"<< m_VCUtestResponse[m_ChannelECU].channel<<"com pullup selecionável montado corretamente";
            }
            else
            {
                qDebug() << "Canal COM PROBLEMA! Canal"<< m_VCUtestResponse[m_ChannelECU].channel<<"NÃO está com pullup selecionável montado corretamente";
                m_testResult.description[m_Channel] = "Canal "+QString::number(m_VCUtestResponse[m_ChannelECU].channel)+" fora do esperado no teste de pullup selecionável. É esperado que leia 2,5V. "
                                                      "Valor de Tensão Lido: "+QString::number(m_VCUtestResponse[m_ChannelECU].voltage);
                m_errorCounter++;
            }
            m_state = Test_FTInputVerify_SelectablePullUpTest::State::TurnOFFTesterChannel;
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::TurnOFFTesterChannel:
        {
            m_testerConfig.voltage = V_0V;
            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTVoltageInputConfig(m_ProtDataTester, m_Channel, m_testerConfig.voltage, &m_request);
            }
            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTInputVerify_SelectablePullUpTest::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {
                m_state = Test_FTInputVerify_SelectablePullUpTest::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::SendToOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_Channel] = TestResult::Pass;
                m_Channel++;
                m_ChannelECU++;
                m_secondProgressBarValue = ((static_cast<float>(m_Channel)/static_cast<float>(numberOfChannels))*100);
                emit setSecondProgressBarValue(m_secondProgressBarValue);
                if(m_Channel <= numberOfChannels)
                {
                    m_state = Test_FTInputVerify_SelectablePullUpTest::State::SetTesterChannel;
                }
                else
                {
                    m_state = Test_FTInputVerify_SelectablePullUpTest::State::End;
                }
            }
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::SendToNOKBuffer:
        {
            if(m_request.isFinished)
            {
                m_testResult.resultByChannel[m_Channel] = TestResult::Fail;
                m_Channel++;
                m_ChannelECU++;
                m_secondProgressBarValue = ((static_cast<float>(m_Channel)/static_cast<float>(numberOfChannels))*100);
                emit setSecondProgressBarValue(m_secondProgressBarValue);
                if(m_Channel <= numberOfChannels)
                {
                    m_state = Test_FTInputVerify_SelectablePullUpTest::State::SetTesterChannel;
                }
                else
                {
                    m_state = Test_FTInputVerify_SelectablePullUpTest::State::End;
                }
            }
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::End:
        {
            if(testPass)
            {
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de PullUp Selecionável das Entradas Brancas APROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            else
            {
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de PullUp Selecionável das Entradas Brancas REPROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            m_TestResultController->sendResultToDatabase(&m_testResult);

            m_testResultList.append(&m_testResult);
            emit Signal_FTInputVerify_SignalBand_End();
            m_state = Test_FTInputVerify_SelectablePullUpTest::State::Idle;
            return true;
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::Canceled:
        {
            m_state = Test_FTInputVerify_SelectablePullUpTest::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTInputVerify_SelectablePullUpTest::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTInputVerify_SelectablePullUpTest::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTInputVerify_SelectablePullUpTest::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTInputVerify_SelectablePullUpTest* device = static_cast<Test_FTInputVerify_SelectablePullUpTest*>(instance);
    device->RxPackets.append(packet);
}

Test_FTInputVerify_SelectablePullUpTest::VCUtestResponse Test_FTInputVerify_SelectablePullUpTest::readReponse(FT_Prot_V2_Requests *m_request)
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

void Test_FTInputVerify_SelectablePullUpTest::slot_CancelButtonClicked()
{
    m_state = Test_FTInputVerify_SelectablePullUpTest::State::Canceled;
}
