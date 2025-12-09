#include "Test_FTSensorInputVerify_AccelerometerGyroscope.h"

Test_FTSensorInputVerify_AccelerometerGyroscope::Test_FTSensorInputVerify_AccelerometerGyroscope(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                                                 FT_Prot_V2_Comm* protocolECU,
                                                                                                 Process_Controller* processCtrl,
                                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                                                 FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                                                 QVector<TestResult*>& testResultList,
                                                                                                 TestResult_Controller *testResultController,
                                                                                                 SerialCommunication *serialCommunication) :
    RxPackets(),
    m_state(Test_FTSensorInputVerify_AccelerometerGyroscope::State::Idle),
    m_axis_state(Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis),
    m_TimeStamp(0),
    m_request(),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU),
    m_testResultList(testResultList),
    m_TestResultController(testResultController),
    m_serialCommunication(serialCommunication)
{
    m_testResult.result = TestResult::NotTested;
    m_testResult.resultByChannel.resize(3);
    m_testResult.description.resize(3);

    // m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;
    testPass = true;
    m_configFinished = false;

    m_messageToRobot = 0b01101010;
}

bool Test_FTSensorInputVerify_AccelerometerGyroscope::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::Start:
        {
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis;
            m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::ProtocolConfiguration;
            m_secondProgressBarValue = 0;
            emit sendMessageToTextBox("Iniciou o Teste de Acelerômetro e Giroscópio");
            emit setCancelButtonEnable(true);
            emit setCancelButtonOpacity(1.0);
            emit setSecondProgressBarValue(m_secondProgressBarValue);
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::ProtocolConfiguration:
        {
            m_protocolECU->ChangeDestiny(m_ProtDataECU, IDevice::ECU_Control);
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
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::Start;
                }
            }
            // m_configFinished = true;  //retirar depois

            if(m_configFinished == true)
            {
                m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SetRobotPosition;
            }
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::SetRobotPosition:
        {
            switch(m_axis_state)
            {
                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis:
                {
                    // Padrao da mensagem pro robo: *as vezes o arduino buga com algumas selecoes de bits, mude algum dontcare nesses casos
                    // dontcare state(1) 1 ang1 2 ang2 3 ang3
                    // m_messageToRobot = 0b01001100;  // com 3 eixos
                    m_messageToRobot = 0b01001100;  // com 2 eixos
                    emit sendMessageToTextBox("Solicitando Leitura de Acelerômetro e Giroscópio do Eixo Z");
                    qDebug() << m_axis_state << " => Solicitando Leitura de Acelerometro e Giroscopio do Eixo Z";
                }
                break;

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::YAxis:
                {
                    // m_messageToRobot = 0b01001011;  // com 3 eixos
                    m_messageToRobot = 0b01001011;  // com 2 eixos
                    emit sendMessageToTextBox("Solicitando Leitura de Acelerômetro e Giroscópio do Eixo Y");
                    qDebug() << m_axis_state << " => Solicitando Leitura de Acelerometro e Giroscopio do Eixo Y";
                }
                break;

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::XAxis:
                {
                    // m_messageToRobot = 0b01110110;  // com 3 eixos
                    m_messageToRobot = 0b01000010;  // com 2 eixos
                    emit sendMessageToTextBox("Solicitando Leitura de Acelerômetro e Giroscópio do Eixo X");
                    qDebug() << m_axis_state << " => Solicitando Leitura de Acelerometro e Giroscopio do Eixo X";
                }
                break;

                // case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::Rest:
                // {
                //     m_messageToRobot = 0b01100000;  // com 3 eixos
                //     emit sendMessageToTextBox("Solicitando Leitura de Acelerômetro e Giroscópio na Posição de Repouso");
                //     qDebug() << m_axis_state << " => Solicitando Leitura de Acelerometro e Giroscopio na Posicao de Repouso";
                // }
                // break;
            }
            m_serialCommunication->write(QString(m_messageToRobot).toStdString().c_str());
            qDebug() << m_axis_state << " => Enviado \""<< QString(m_messageToRobot).toStdString().c_str() << "\"";
            // m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendInfoToVCU;
            m_TimeRef = QDateTime::currentMSecsSinceEpoch();;
            m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::WaitRobot;
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::WaitRobot:
        {
            if(QDateTime::currentMSecsSinceEpoch() - m_TimeRef > 1500)
            {
                m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendInfoToVCU;
            }
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendInfoToVCU:
        {
            m_protocolECU->Test_RequestAccelerometerGyroscope(m_ProtDataECU, &m_request);
            m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::WaitVCU;
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::ResultValidation;
                }
                else
                {
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendInfoToVCU;
                }
            }
            // m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::ResultValidation;  //retirar depois
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::ResultValidation:
        {
            m_VCUtestResponse = readReponse(&m_request);
            switch(m_axis_state)
            {
                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis:
                {
                    if(m_VCUtestResponse.z_axis > z_axisMin && m_VCUtestResponse.z_axis < z_axisMax)
                    {
                        qDebug() << "* Eixo Z Aprovado!";
                        m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToOKBuffer;
                    }
                    else
                    {
                        qDebug() << "* Eixo Z Reprovado!";
                        m_testResult.description[m_axis_state] = "Valor de Acelerômetro no Eixo Z Lido Errado.\nEsperado: " +
                                                                    QString::number(z_axisMin, 'f', 2) + " < Resultado < " + QString::number(z_axisMax, 'f', 2) +
                                                                    "\nResultado: " + QString::number(m_VCUtestResponse.z_axis, 'f', 5);
                        m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToNOKBuffer;
                        testPass = false;
                    }
                }
                break;

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::YAxis:
                {
                    if(m_VCUtestResponse.y_axis > y_axisMin && m_VCUtestResponse.y_axis < y_axisMax)
                    {
                        qDebug() << "* Eixo Y Aprovado!";
                        m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToOKBuffer;
                    }
                    else
                    {
                        qDebug() << "* Eixo Y Reprovado!";
                        m_testResult.description[m_axis_state] = "Valor de Acelerômetro no Eixo Y Lido Errado.\nEsperado: " +
                                                                     QString::number(y_axisMin, 'f', 2) + " < Resultado < " + QString::number(y_axisMax, 'f', 2) +
                                                                     "\nResultado: " + QString::number(m_VCUtestResponse.y_axis, 'f', 5);
                        m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToNOKBuffer;
                        testPass = false;
                    }
                }
                break;

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::XAxis:
                {
                    if(m_VCUtestResponse.x_axis > x_axisMin && m_VCUtestResponse.x_axis < x_axisMax)
                    {
                        qDebug() << "* Eixo X Aprovado!";
                        m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToOKBuffer;
                    }
                    else
                    {
                        qDebug() << "* Eixo X Reprovado!";
                        m_testResult.description[m_axis_state] = "Valor de Acelerômetro no Eixo X Lido Errado.\nEsperado: " +
                                                                     QString::number(x_axisMin, 'f', 2) + " < Resultado < " + QString::number(x_axisMax, 'f', 2) +
                                                                     "\nResultado: " + QString::number(m_VCUtestResponse.x_axis, 'f', 5);
                        m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToNOKBuffer;
                        testPass = false;
                    }
                }
                break;

                // case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::Rest:
                // {
                //     if(m_VCUtestResponse.x_axis > x_axisMin && m_VCUtestResponse.x_axis < x_axisMax)
                //     {
                //         qDebug() << "* Estado de Rest Aprovado!";
                //         m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToOKBuffer;
                //     }
                //     else
                //     {
                //         qDebug() << "* Estado de Rest Reprovado!";
                //         m_testResult.description[m_axis_state] = "Valor de Acelerômetro no Repouso Lido Errado. Esperado 1.15G - "
                //                                                  "Valor de Aceleração Lido: "+QString::number(m_VCUtestResponse.x_axis);
                //         m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToNOKBuffer;
                //         testPass = false;
                //     }
                // }
                // break;
            }
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToOKBuffer:
        {
            switch(m_axis_state)
            {

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis:
                {
                    m_testResult.resultByChannel[m_axis_state] = TestResult::Pass;
                    // m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(4))*100);  // com 3 eixos
                    m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(3))*100);  // com 2 eixos
                    emit setSecondProgressBarValue(m_secondProgressBarValue);
                    m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::YAxis;
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SetRobotPosition;
                }
                break;

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::YAxis:
                {
                    m_testResult.resultByChannel[m_axis_state] = TestResult::Pass;
                    // m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(4))*100);  // com 3 eixos
                    m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(3))*100);  // com 2 eixos
                    emit setSecondProgressBarValue(m_secondProgressBarValue);
                    m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::XAxis;
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SetRobotPosition;
                }
                break;

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::XAxis:
                {
                    m_testResult.resultByChannel[m_axis_state] = TestResult::Pass;
                    // m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(4))*100);  // com 3 eixos
                    m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(3))*100);  // com 2 eixos
                    emit setSecondProgressBarValue(m_secondProgressBarValue);
                    // m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::Rest;  // com 3 eixos
                    m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis;  // com 2 eixos
                    // m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SetRobotPosition;  // com 3 eixos
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::End;  // com 2 eixos
                }
                break;

                // case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::Rest:
                // {
                //     m_testResult.resultByChannel[m_axis_state] = TestResult::Pass;
                //     m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(4))*100);
                //     emit setSecondProgressBarValue(m_secondProgressBarValue);
                //     m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis;
                //     m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::End;
                // }
                // break;
            }
            // m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::End;
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::SendToNOKBuffer:
        {
            switch(m_axis_state)
            {

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis:
                {
                    m_testResult.resultByChannel[m_axis_state] = TestResult::Fail;
                    // m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(4))*100);  // com 3 eixos
                    m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(3))*100);  // com 2 eixos
                    emit setSecondProgressBarValue(m_secondProgressBarValue);
                    emit channelListUpdate("Canal "+QString::number(m_axis_state+1), groupName, name, m_testResult.description[m_axis_state]); //envia para a lista o canal que está com erro. Deve ser colocado apenas quando dá erro
                    m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::YAxis;
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SetRobotPosition;
                }
                break;

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::YAxis:
                {
                    m_testResult.resultByChannel[m_axis_state] = TestResult::Fail;
                    // m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(4))*100);  // com 3 eixos
                    m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(3))*100);  // com 2 eixos
                    emit setSecondProgressBarValue(m_secondProgressBarValue);
                    emit channelListUpdate("Canal "+QString::number(m_axis_state+1), groupName, name, m_testResult.description[m_axis_state]); //envia para a lista o canal que está com erro. Deve ser colocado apenas quando dá erro
                    m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::XAxis;
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SetRobotPosition;
                }
                break;

                case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::XAxis:
                {
                    m_testResult.resultByChannel[m_axis_state] = TestResult::Fail;
                    // m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(4))*100);  // com 3 eixos
                    m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(3))*100);  // com 2 eixos
                    emit setSecondProgressBarValue(m_secondProgressBarValue);
                    emit channelListUpdate("Canal "+QString::number(m_axis_state+1), groupName, name, m_testResult.description[m_axis_state]); //envia para a lista o canal que está com erro. Deve ser colocado apenas quando dá erro
                    // m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::Rest;  // com 3 eixos
                    m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis;  // com 2 eixos
                    // m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::SetRobotPosition;  // com 3 eixos
                    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::End;  // com 2 eixos
                }
                break;

                // case Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::Rest:
                // {
                //     m_testResult.resultByChannel[m_axis_state] = TestResult::Fail;
                //     m_secondProgressBarValue = ((static_cast<float>(m_axis_state+1)/static_cast<float>(4))*100);
                //     emit setSecondProgressBarValue(m_secondProgressBarValue);
                //     m_axis_state = Test_FTSensorInputVerify_AccelerometerGyroscope::Axis_State::ZAxis;
                //     m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::End;
                // }
                // break;
            }
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::End:
        {
            if(testPass)
            {
                m_testResult.result = TestResult::Pass;
                testState = Pass;
                emit sendMessageToTextBox("Teste de Acelerômetro Giroscópio APROVADO");
                emit testStateUpdate(testState, groupName, name);
                qDebug() << "Teste de Acelerômetro Giroscópio APROVADO";
            }
            else
            {
                m_testResult.result = TestResult::Fail;
                testState = Fail;
                emit sendMessageToTextBox("Teste de Acelerômetro Giroscópio REPROVADO");
                emit testStateUpdate(testState, groupName, name);
                qDebug() << "Teste de Acelerômetro Giroscópio REPROVADO";
            }
            m_TestResultController->sendResultToDatabase(&m_testResult);

            m_testResultList.append(&m_testResult);
            m_messageToRobot = 0b00101010;  // *
            m_serialCommunication->write(QString(m_messageToRobot).toStdString().c_str());
            qDebug() << "Desligando VCU, Enviando \"" << m_messageToRobot << "\"";
            m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::Idle;
            return true;
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::Canceled:
        {              
            m_messageToRobot = 0b00101010;  // *
            m_serialCommunication->write(QString(m_messageToRobot).toStdString().c_str());
            qDebug() << "Enviando o Braco Robotico para Posicao de Repouso e Desligando VCU, Enviando \"" << m_messageToRobot << "\"";
            m_testResult.result = TestResult::Fail;
            testState = Fail;
            // emit testStateUpdate(testState, groupName, name);
            m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTSensorInputVerify_AccelerometerGyroscope::State::Idle:
        {
            m_testResult.group.clear();
            m_testResult.name.clear();
            m_testResult.lote.clear();
            m_testResult.serie.clear();
            m_testResult.testerId.clear();
            m_testResult.description.clear();
            m_testResult.description.resize(3);
            // m_testResult.resultByChannel.resize(3);
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTSensorInputVerify_AccelerometerGyroscope::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTSensorInputVerify_AccelerometerGyroscope* device = static_cast<Test_FTSensorInputVerify_AccelerometerGyroscope*>(instance);
    device->RxPackets.append(packet);
}

Test_FTSensorInputVerify_AccelerometerGyroscope::VCUtestResponse Test_FTSensorInputVerify_AccelerometerGyroscope::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;
    int _xOffset = 0;
    int _yOffset = 4;
    int _zOffset = 8;
    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            _VCUtestResponse.x_axis = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _xOffset);
            _VCUtestResponse.y_axis = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _yOffset);
            _VCUtestResponse.z_axis = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _zOffset);
            qDebug() << "Valor lido em X: " << _VCUtestResponse.x_axis;
            qDebug() << "Valor lido em Y: " << _VCUtestResponse.y_axis;
            qDebug() << "Valor lido em Z: " << _VCUtestResponse.z_axis;
        }
    }
    return _VCUtestResponse;
}

void Test_FTSensorInputVerify_AccelerometerGyroscope::slot_CancelButtonClicked()
{
    m_state = Test_FTSensorInputVerify_AccelerometerGyroscope::State::Canceled;
}
