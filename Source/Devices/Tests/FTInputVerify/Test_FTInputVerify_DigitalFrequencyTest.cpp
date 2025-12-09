#include "Test_FTInputVerify_DigitalFrequencyTest.h"

Test_FTInputVerify_DigitalFrequencyTest::Test_FTInputVerify_DigitalFrequencyTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                 FT_Prot_V2_Comm* protocolECU,
                                                                                 Process_Controller* processCtrl,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                 QVector<TestResult*>& testResultList,
                                                                                 TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTInputVerify_DigitalFrequencyTest::State::Start),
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

    m_Channel = 1;

    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    testPass = true;

    m_configFinished = false;

    m_VCUtestResponse.resize(37);
}

bool Test_FTInputVerify_DigitalFrequencyTest::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTInputVerify_DigitalFrequencyTest::State::Start:
        {
            qDebug() << "Iniciou Teste";
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            m_state = Test_FTInputVerify_DigitalFrequencyTest::State::ProtocolConfiguration;
            m_Channel = 1;
            m_ChannelECU = 0;
            m_secondProgressBarValue = 0;
            emit Signal_FTInputVerify_SquareWaveSignal_Start();
            emit sendMessageToTextBox("Iniciou o Teste de Frequência Digital das Entradas Brancas");
            emit setSecondProgressBarValue(m_secondProgressBarValue);
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::ProtocolConfiguration:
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
                    m_state = Test_FTInputVerify_DigitalFrequencyTest::State::Start;
                }
            }

            if(m_configFinished)
            {
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->ChangeDestiny(m_ProtDataTester, IDevice::Input_Control);
                }
                m_state = Test_FTInputVerify_DigitalFrequencyTest::State::SetTesterChannel;
            }
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::SetTesterChannel:
        {
            if(m_Channel <= 20)
            {
                m_testerConfig.frequency = F_160kHz;
            }
            else if(m_Channel > 20 && m_Channel <= 28)
            {
                m_testerConfig.frequency = F_15kHz;
            }
            else if(m_Channel > 28)
            {
                m_testerConfig.frequency = F_300kHz;
            }
            if(m_Channel <= numberOfChannels)
            {
                qDebug() << "                                                     ";
                qDebug() << "*****************************************************";
                qDebug() << "Inicio do Teste de Frequência Digital do Canal"<<m_Channel<<"de Entrada Branca da VCU";
                qDebug() << "*****************************************************";
                qDebug() << "                                                     ";
                qDebug() << "Solicitado leitura do canal"<<m_Channel<<"da VCU";
                emit sendMessageToTextBox("Solicitando Leitura de Frequência Digital da Entrada Branca "+QString::number(m_Channel)+" da VCU.");
                foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
                {
                    protocolTester->Tester_FTFrequencyInputConfig(m_ProtDataTester, m_Channel, m_testerConfig.frequency, &m_request);
                }
                m_state = Test_FTInputVerify_DigitalFrequencyTest::State::WaitTester;
            }
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::WaitTester:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTInputVerify_DigitalFrequencyTest::State::SendInfoToVCU;
                }
            }
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::SendInfoToVCU:
        {
            m_protocolECU->Test_RequestInputData(m_ProtDataECU, m_ChannelECU, m_ECUConfig.measureType, m_ECUConfig.pullUpDn, &m_request);
            m_state = Test_FTInputVerify_DigitalFrequencyTest::State::WaitVCU;
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::WaitVCU:
        {
            if (m_request.isFinished)
            {
                if (!m_request.haveError)
                {
                    m_state = Test_FTInputVerify_DigitalFrequencyTest::State::ChannelValidation;
                }
            }
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::ChannelValidation:
        {
            if(m_Channel <= 20)
            {
                if(m_VCUtestResponse[m_ChannelECU].frequency > lowerLimitDigitalFreq160k && m_VCUtestResponse[m_ChannelECU].frequency < uperLimitDigitalFreq160k) //a tensão deve ser próxima a zero
                {
                    qDebug() << "Canal OK! Canal"<< m_VCUtestResponse[m_ChannelECU].channel<<"leu a frequência digital corretamente";
                }
                else
                {
                    qDebug() << "Canal COM PROBLEMA! Canal"<< m_VCUtestResponse[m_ChannelECU].channel<<"NÃO leu a frequência digital corretamente";
                    m_testResult.description[m_Channel] = "Canal "+QString::number(m_VCUtestResponse[m_Channel - 1].channel)+" fora do esperado. É esperado que leia 160 kHz. "
                                                          "Valor de Frequência Lido: "+QString::number(m_VCUtestResponse[m_Channel - 1].frequency);
                    m_errorCounter++;
                }
            }
            else if(m_Channel > 20 && m_Channel <= 28)
            {
                if(m_VCUtestResponse[m_ChannelECU].frequency > lowerLimitDigitalFreq15k && m_VCUtestResponse[m_ChannelECU].frequency < uperLimitDigitalFreq15k) //a tensão deve ser próxima a zero
                {
                    qDebug() << "Canal OK! Canal"<< m_VCUtestResponse[m_ChannelECU].channel<<"leu a frequência digital corretamente";
                }
                else
                {
                    qDebug() << "Canal COM PROBLEMA! Canal"<< m_VCUtestResponse[m_ChannelECU].channel<<"NÃO leu a frequência digital corretamente";
                    m_testResult.description[m_Channel] = "Canal "+QString::number(m_VCUtestResponse[m_Channel - 1].channel)+" fora do esperado. É esperado que leia 15 kHz. "
                                                          "Valor de Frequência Lido: "+QString::number(m_VCUtestResponse[m_Channel - 1].frequency);
                    m_errorCounter++;
                }
            }
            else if(m_Channel > 28)
            {
                if(m_VCUtestResponse[m_ChannelECU].frequency > lowerLimitDigitalFreq300k && m_VCUtestResponse[m_ChannelECU].frequency < uperLimitDigitalFreq300k) //a tensão deve ser próxima a zero
                {
                    qDebug() << "Canal OK! Canal"<< m_VCUtestResponse[m_ChannelECU].channel<<"leu a frequência digital corretamente";
                }
                else
                {
                    qDebug() << "Canal COM PROBLEMA! Canal"<< m_VCUtestResponse[m_ChannelECU].channel<<"NÃO leu a frequência digital corretamente";
                    m_testResult.description[m_Channel] = "Canal "+QString::number(m_VCUtestResponse[m_Channel - 1].channel)+" fora do esperado. É esperado que leia 300 kHz. "
                                                          "Valor de Frequência Lido: "+QString::number(m_VCUtestResponse[m_Channel - 1].frequency);
                    m_errorCounter++;
                }
            }
            m_state = Test_FTInputVerify_DigitalFrequencyTest::State::TurnOFFTesterChannel;
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::TurnOFFTesterChannel:
        {
            m_testerConfig.frequency = F_0Hz;
            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Tester_FTFrequencyInputConfig(m_ProtDataTester, m_Channel, m_testerConfig.frequency, &m_request);
            }
            if(m_errorCounter != 0)
            {
                m_errorCounter = 0;
                m_state = Test_FTInputVerify_DigitalFrequencyTest::State::SendToNOKBuffer;
                testPass = false;
            }
            else
            {
                m_state = Test_FTInputVerify_DigitalFrequencyTest::State::SendToOKBuffer;
            }

        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::SendToOKBuffer:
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
                    m_state = Test_FTInputVerify_DigitalFrequencyTest::State::SetTesterChannel;
                }
                else
                {
                    m_state = Test_FTInputVerify_DigitalFrequencyTest::State::End;
                }
            }
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::SendToNOKBuffer:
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
                    m_state = Test_FTInputVerify_DigitalFrequencyTest::State::SetTesterChannel;
                }
                else
                {
                    m_state = Test_FTInputVerify_DigitalFrequencyTest::State::End;
                }
            }
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::End:
        {
            if(testPass)
            {
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de Frequência Digital das Entradas Brancas APROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            else
            {
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de Frequência Digital das Entradas Brancas REPROVADO");
                emit testStateUpdate(testState, groupName, name);
            }
            m_TestResultController->sendResultToDatabase(&m_testResult);

            m_testResultList.append(&m_testResult);
            emit Signal_FTInputVerify_SquareWaveSignal_End();
            m_state = Test_FTInputVerify_DigitalFrequencyTest::State::Idle;
            return true;
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::Canceled:
        {
            m_state = Test_FTInputVerify_DigitalFrequencyTest::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTInputVerify_DigitalFrequencyTest::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTInputVerify_DigitalFrequencyTest::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTInputVerify_DigitalFrequencyTest::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTInputVerify_DigitalFrequencyTest* device = static_cast<Test_FTInputVerify_DigitalFrequencyTest*>(instance);
    device->RxPackets.append(packet);
}

Test_FTInputVerify_DigitalFrequencyTest::VCUtestResponse Test_FTInputVerify_DigitalFrequencyTest::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUResponse;
    int _offset = 0;
    int _voltageOffset = 3;
    int _frequencyOffset = 5;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            _VCUResponse.channel = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _offset);
            _VCUResponse.measureType = m_request->Response.Payload[2];
            _VCUResponse.voltage = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _voltageOffset);
            _VCUResponse.frequency = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _frequencyOffset);
        }
    }
    return _VCUResponse;
}

void Test_FTInputVerify_DigitalFrequencyTest::slot_CancelButtonClicked()
{
    m_state = Test_FTInputVerify_DigitalFrequencyTest::State::Canceled;
}


