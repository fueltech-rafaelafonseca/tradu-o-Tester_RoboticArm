#include "Tester_Main_Device.h"
#include <QDebug>

Tester_Main_Device::Tester_Main_Device(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                       Process_Controller* processCtrl,
                                       QVector<Test_Base*>& testList,
                                       QVector<TestResult*>& testResult,
                                       TestResult_Controller *testResultController,
                                       Configuration_Controller *configController,
                                       SerialConnection_Controller *serialConnectionController,
                                       SerialCommunication *serialCommunication,
                                       QList<QSerialPortInfo> *serialInfo,
                                       QObject* parent) :
    QObject(parent),
    RxPackets(),
    m_state(Tester_Main_Device::State::ProtRegisterTester),
    m_protocolTesterVector(protocolTesterVec),
    m_TimeStamp(0),
    m_request(),
    m_processCtrl(processCtrl),
    m_ProtDataTester(),
    m_ProtDataECU(),
    m_testList(testList),
    m_testResultList(testResult),
    m_reader(),
    m_TestResultController(testResultController),
    m_configController(configController),
    m_serialConnectionController(serialConnectionController),
    m_serialCommunication(serialCommunication),
    m_serialInfo(serialInfo)
{
    connect(&m_reader,                  &XMLReader::sendMessageToTextBox,                   this,       &Tester_Main_Device::sendMessageToTextBox);
    connect(&m_reader,                  &XMLReader::testStateUpdate,                        this,       &Tester_Main_Device::testStateUpdate);
    connect(&m_reader,                  &XMLReader::channelListUpdate,                      this,       &Tester_Main_Device::channelListUpdate);
    connect(&m_reader,                  &XMLReader::setSecondProgressBarValue,              this,       &Tester_Main_Device::setSecondProgressBarValue);
    connect(&m_reader,                  &XMLReader::setCancelButtonEnable,                  this,       &Tester_Main_Device::cancelButtonEnableSet);
    connect(&m_reader,                  &XMLReader::setCancelButtonOpacity,                 this,       &Tester_Main_Device::setCancelButtonOpacity);
    connect(this,                       &Tester_Main_Device::signal_CancelButtonClicked,    &m_reader,  &XMLReader::cancelButtonClicked);
    connect(&m_trySerialConnection,     &QTimer::timeout,                                   this,       &Tester_Main_Device::serialConnection);
    connect(&m_serialCommunication_FT,  &SerialCommunicationFT::serialConnectedFT,          this,       &Tester_Main_Device::serialConnected);
    connect(this,                       &Tester_Main_Device::serialFTConnectionExists,      m_serialConnectionController, &SerialConnection_Controller::serialFTConnectionExists);
    
    m_testerId = m_configController->getIdentifier();
    m_testIndex = 0;
    m_messageToRobot = 0b00000000;
    // m_noSerial = "1234567891FT70000000";
    for(int i=0; i<20; i++) m_noSerial.append(0xFF);  // quando nao tem serial na placa é tudo 0xFF
}

void Tester_Main_Device::Timming_Proc()
{
    switch(m_state)
    {
        case Tester_Main_Device::ProtRegisterTester:
        {
            foreach(FT_Prot_V2_Comm* protocolTester, m_protocolTesterVector)
            {
                protocolTester->Register(&m_ProtDataTester, IDevice::Source_Control, this, &Tester_Main_Device::rxHandler);
            }
        }
        break;

        case Tester_Main_Device::ReadQRCode:
        {
            m_messageToRobot = 0b01000000;  // @
            if(m_produto == "FT700" || m_produto == "FT700PLUS")
            {
                m_serialCommunication->write(QString(m_messageToRobot).toStdString().c_str());
                qDebug() << "Ligando FT700A, Enviando \"" << m_messageToRobot << "\"";
                m_execOnlyA = true;
                m_state = Tester_Main_Device::State::TurnONVCU;
                // if(!m_serialCommunication_FT.isOpen())
                // {
                //     m_trySerialConnection.start(1000);
                //     m_TimeRef = QDateTime::currentMSecsSinceEpoch();;
                //     m_state = Tester_Main_Device::State::WaitSerialConnection;
                // }
            }
            // else if(m_produto == "FT700 B" || m_produto == "FT700PLUS B")
            // {
            //     m_execOnlyB = true;
                // if(!m_serialCommunication_FT.isOpen())
                // {
                //     m_trySerialConnection.start(1000);
                //     m_TimeRef = QDateTime::currentMSecsSinceEpoch();;
                //     m_state = Tester_Main_Device::State::WaitSerialConnection;
                // }
            // }
            else
            {
                m_serialCommunication->write(QString(m_messageToRobot).toStdString().c_str());
                qDebug() << "Ligando FT700, Enviando \"" << m_messageToRobot << "\"";
                qDebug() << "é produto fechado";
                m_state = Tester_Main_Device::State::TurnONVCU;
                // if(!m_serialCommunication_FT.serialFTOpen)
                // {
                //     m_trySerialConnection.start(1000);
                //     m_TimeRef = QDateTime::currentMSecsSinceEpoch();;
                //     m_state = Tester_Main_Device::State::WaitSerialConnection;
                // }
            }
        }
        break;

        case Tester_Main_Device::TurnONVCU:
        {
            m_messageToRobot = 0b01000000;  // @
            m_serialCommunication->write(QString(m_messageToRobot).toStdString().c_str());
            qDebug() << "Ligando VCU, Enviando \"" << m_messageToRobot << "\"";
            if(!m_serialCommunication_FT.serialFTOpen)
            {
                m_trySerialConnection.start(1000);
                m_TimeRef = QDateTime::currentMSecsSinceEpoch();;
                m_state = Tester_Main_Device::State::WaitSerialConnection;
            }
        }
        break;

        case Tester_Main_Device::WaitSerialConnection:
        {
            // if(m_completeTest && m_serialCommunication_FT.isOpen())
            // {
            //     m_state = Tester_Main_Device::State::StartTest;
            // }
        }
        break;

        case Tester_Main_Device::ProtRegiterVCU:
        {
            m_ECU_Prot->Register(&m_ProtDataECU, IDevice::ECU_Control, this, &Tester_Main_Device::rxHandler);
            // m_state = Tester_Main_Device::State::ReadXML;
            m_TimeRef = QDateTime::currentMSecsSinceEpoch();;
            m_state = Tester_Main_Device::State::GetSerial;
        }
        break;

        case Tester_Main_Device::GetSerial:
        {
            m_ECU_Prot->ID_Request(&m_ProtDataECU, &m_request);
            m_state = Tester_Main_Device::State::SerialVerification;
        }
        break;

        case Tester_Main_Device::SerialVerification:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_qrCode_Array = DataConverters::StringToArray(m_qrCode.toStdString());  // qrCode lido da etiqueta
                    m_qrCode_Array.remove(20, 1);
                    // trato o payload para pegar somente os bytes 13-32
                    m_serialNumber = QByteArray(m_request.Response.Payload);                 // qrCode ja gravado na placa
                    m_serialNumber = m_serialNumber.mid(13, 20);

                    if(m_serialNumber != m_noSerial && m_serialNumber != m_qrCode_Array)     // verifica se tem serial gravado
                    {
                        // popup janela de regravar serial
                        qDebug() << "Gravar Serial Number?";
                        emit sendTextToSerialNumber(m_serialNumber);
                        emit sendTextToQrCode(m_qrCode_Array);
                        emit callSerialScreen();
                        m_state = Tester_Main_Device::State::WaitSerialConnection;           // estado que nao faz nada, so espera o pressionamento do botao
                    }
                    else
                    {
                        // qrCodeHandler(m_serialNumber);                                       // se seriais iguais, refaz o processo para usar a serial que esta gravada na placa
                        m_state = Tester_Main_Device::State::WriteSerial;
                    }
                }
                else
                {
                    m_messageToRobot = 0b00101010;  // *
                    m_serialCommunication->write(QString(m_messageToRobot).toStdString().c_str());
                    qDebug() << "Desligando VCU, Enviando \"" << m_messageToRobot << "\"";
                    m_state = Tester_Main_Device::State::Idle;
                    // m_anyTestFail = true;
                    emit testExecFinished();
                    qDebug() << "Erro ao ler Serial Number";
                    emit sendMessageToTextBox("Erro ao ler o Serial Number.");
                    emit changeColors(true);
                }
            }
        }
        break;

        case Tester_Main_Device::WriteSerial:
        {
            m_ECU_Prot->Set_Serial_Number(&m_ProtDataECU, m_qrCode_Array, &m_request);
            qDebug() << "Gravando Serial Number";
            emit sendMessageToTextBox("Gravando Serial Number FT700");
            m_state = Tester_Main_Device::State::WaitVCU;
        }
        break;

        case Tester_Main_Device::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError && !m_request.Response.isNACK)
                {
                    qDebug() << "Serial Number Gravado.";
                    emit sendMessageToTextBox("Serial Number gravado corretamente.");
                    m_state = Tester_Main_Device::State::ReadXML;
                }
                else
                {
                    if(QDateTime::currentMSecsSinceEpoch() - m_TimeRef > 10000)
                    {
                        m_messageToRobot = 0b00101010;  // *
                        m_serialCommunication->write(QString(m_messageToRobot).toStdString().c_str());
                        qDebug() << "Desligando VCU, Enviando \"" << m_messageToRobot << "\"";
                        // m_anyTestFail = true;
                        emit testExecFinished();
                        qDebug() << "Erro ao gravar Serial Number";
                        emit sendMessageToTextBox("Erro ao tentar gravar o Serial Number.");
                        emit changeColors(true);
                        m_state = Tester_Main_Device::State::Idle;
                    }
                    else
                    {
                        m_state = Tester_Main_Device::State::WriteSerial;
                    }
                }
            }
        }
        break;

        case Tester_Main_Device::State::ReadXML:
        {
            m_testList.clear();
            QString filePath = ":/Assets/teste_acel_giro.xml";
            if (m_reader.loadXMLFile(filePath, m_testList, m_protocolTesterVector, m_ECU_Prot, m_processCtrl, &m_ProtDataTester, &m_ProtDataECU, m_testResultList, m_TestResultController, m_serialCommunication, m_lote, m_serie, m_testerId))
            {
                if(m_completeTest == true)
                {
                    m_state = Tester_Main_Device::State::StartTest;
                }
                else
                {
                    m_state = Tester_Main_Device::State::Idle;
                }
                m_testListLength = m_testList.length();
            }
            else
            {
                qDebug() << "Erro ao Ler o Arquivo XML.";
            }

            if(m_execOnlyA)
            {
                int _listSize = m_testList.size();
                for (int _count =_listSize - 1; _count >= 0; _count--)
                {
                    Test_Base* _test = m_testList.at(_count);
                    if (_test->boardType == Test_Base::BoardTypeEnum::Placa_B)
                    {
                        delete _test;
                        m_testList.removeAt(_count);
                    }
                }
            }

            if(m_execOnlyB)
            {
                int _listSize = m_testList.size();
                for (int _count =_listSize - 1; _count >= 0; _count--)
                {
                    Test_Base* _test = m_testList.at(_count);
                    if (_test->boardType == Test_Base::BoardTypeEnum::Placa_A)
                    {
                        delete _test;
                        m_testList.removeAt(_count);
                    }
                }
            }
            emit testListReady(m_testList);
        }
        break;

        case Tester_Main_Device::State::Idle:
        {
            m_completeTest = false;
            m_testIndex = 0;
            m_partialTestIndex = 0;            
        }
        break;

        case Tester_Main_Device::State::StartTest:
        {
            if ((m_testIndex < m_testList.length() && m_testList.at(m_testIndex)->selected) || (m_testIndex < m_testList.length() && m_completeTest))
            {
                m_numberOfSelected = numberOfSelectedTests(m_testList);

                m_test = m_testList.at(m_testIndex);
                m_state = Tester_Main_Device::State::ExecTest;
            }
            else if (!m_completeTest)
            {
                m_testIndex++;
                m_state = Tester_Main_Device::State::StartTest;
            }

            if(m_testIndex >= m_testList.length())
            {
                m_state = Tester_Main_Device::State::FinishedTest;
            }
        }
        break;

        case Tester_Main_Device::State::ExecTest:
        {
            if (m_test->Timming_Proc())
            {
                m_partialTestProgressBarValue = ((m_partialTestIndex+1)/m_numberOfSelected)*100;
                m_progressBarValue = ((m_testIndex+1)/m_testListLength)*100;

                emit setProgressBarValue(m_progressBarValue);
                emit setPartialTestProgressBarValue(m_partialTestProgressBarValue);

                m_testIndex++;
                m_partialTestIndex++;
                m_state = Tester_Main_Device::State::StartTest;
            }
        }
        break;

        case Tester_Main_Device::State::FinishedTest:
        {           
            m_state = Tester_Main_Device::State::Idle;
            foreach(Test_Base* _testList, m_testList)
            {
                if(_testList->testState == Test_Base::TestStateEnum::Fail)
                {
                    m_anyTestFail = true;
                }
            }
            if(m_anyTestFail)
            {
                qDebug()<< "Algum teste Rodou";
                // emit sendMessageToTextBox("Placa REPROVADA no Teste.");
                emit changeColors(m_anyTestFail);
            }
            else
            {
                qDebug()<< "Todos testes passaram";
                // emit sendMessageToTextBox("Placa APROVADA no Teste.");
                emit changeColors(m_anyTestFail);
            }
            m_anyTestFail = false;
            emit testExecFinished();
        }
        break;
    }
}

IProtocol *Tester_Main_Device::Protocol()
{
    return m_protocolTester;
}

SerialCommunicationFT *Tester_Main_Device::SerialCommunicationFT_Get()
{
    return &m_serialCommunication_FT;
}

void Tester_Main_Device::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Tester_Main_Device* device = static_cast<Tester_Main_Device*>(instance);
    device->RxPackets.append(packet);
}

float Tester_Main_Device::numberOfSelectedTests(QVector<Test_Base *> &testList)
{
    float _selected = 0.0;
    foreach (Test_Base* test, testList)
    {
        if(test->selected)
        {
            _selected++;
        }
    }
    return _selected;
}

void Tester_Main_Device::serialConnected()
{
    if (!m_serialFTFirstConnect)
    {
        m_ECU_Prot = new FT_Prot_V2_Comm(IDevice::Interface_Control, &m_serialCommunication_FT, nullptr, this);
        emit newProtocol(m_ECU_Prot);
        m_serialFTFirstConnect = true;
    }
    emit sendCOMPortToFT700(m_FT700COMPortName);
    emit setChangeIconCOMFT700(true);
    emit sendMessageToTextBox("Conectou na FT700.");
    m_trySerialConnection.stop();
    m_state = Tester_Main_Device::State::ProtRegiterVCU;
}

void Tester_Main_Device::serialConnection()
{
    emit sendMessageToTextBox("Conectando na FT700...");
    if(!m_serialInfo->isEmpty())
    {
        foreach(const QSerialPortInfo &info, *m_serialInfo)
        {
            qDebug() << "Porta COM disponível:" << info.portName() << "\tFabricante: " << info.manufacturer();
            if(info.manufacturer() == "FTDI")
            {
                m_serialCommunication_FT.connectFT(info.portName());
                m_FT700COMPortName = info.portName();
                m_serialConnectionController->SetSerialCommuncationFT(&m_serialCommunication_FT);
                qDebug() << "==== Conectou na FT700 ====";
                m_tryConnectionFT = true;
                // emit startButtonVisibleChanged(true);

                if(m_serialCommunication_FT.isOpen())
                {
                    emit serialFTConnectionExists();
                    serialConnected();
                }
            }
        }
    }
    if(QDateTime::currentMSecsSinceEpoch() - m_TimeRef >= 5000)  // timeout de conexão para conectar no FTDI
    {
        m_anyTestFail = true;
        m_trySerialConnection.stop();
        emit changeColors(m_anyTestFail);
        emit sendMessageToTextBox("Falha de comunicação");
    }
}

void Tester_Main_Device::slot_TestMachine_Start()
{
    m_state = Tester_Main_Device::State::StartTest;
}

bool Tester_Main_Device::slot_CompleteTest()
{
    return m_completeTest = true;
}

void Tester_Main_Device::slot_TestMachine_Reset()
{
    m_completeTest = false;
    m_execOnlyA = false;
    m_execOnlyB = false;
    m_state = Tester_Main_Device::State::Idle;
    m_progressBarValue = 0;
    m_partialTestProgressBarValue = 0;
    m_secondProgressBarValue = 0;
    emit groupStateReset();
    emit setProgressBarValue(m_progressBarValue);
    emit setPartialTestProgressBarValue(m_partialTestProgressBarValue);
    emit setSecondProgressBarValue(m_secondProgressBarValue);
    emit sendMessageToTextBox("Clique no Botão Para Iniciar o Teste.");
    emit resetColors();
}

void Tester_Main_Device::slot_TestMachine_Finished()
{
    m_tryConnectionFT = false;
    m_trySerialConnection.stop();
    m_serialCommunication_FT.disconnectFT();
    emit sendCOMPortToFT700("");
    emit setChangeIconCOMFT700(false);
    m_completeTest = false;
    m_execOnlyA = false;
    m_execOnlyB = false;
    // m_state = Tester_Main_Device::State::Idle;
    // m_state = Tester_Main_Device::State::ProtRegisterTester;
    m_progressBarValue = 0;
    m_partialTestProgressBarValue = 0;
    m_secondProgressBarValue = 0;
    m_testIndex = 0;
    m_partialTestIndex = 0;
    // m_testList.clear();
    emit groupStateReset();
    emit setProgressBarValue(m_progressBarValue);
    emit setPartialTestProgressBarValue(m_partialTestProgressBarValue);
    emit setSecondProgressBarValue(m_secondProgressBarValue);
    emit sendMessageToTextBox("Leia o QR Code do Produto ou PCB Para Iniciar o Teste.");
    emit resetColors();
}

void Tester_Main_Device::slot_TestMachine_NewProduct()
{
    slot_TestMachine_Reset();
    m_state = Tester_Main_Device::State::ProtRegisterTester;
}

void Tester_Main_Device::slot_serialConfirm()
{
    qDebug() << "Sim! Gravar Serial Number";
    m_state = Tester_Main_Device::State::WriteSerial;
}

void Tester_Main_Device::slot_serialDecline()
{
    // m_anyTestFail = true;
    // m_trySerialConnection.stop();
    // emit changeColors(m_anyTestFail);
    qDebug() << "Nâo! Não gravar Serial Number";
    emit sendMessageToTextBox("Serial não regravado.");
    qrCodeHandler(m_serialNumber);                                       // atualiza o qrCode que sera gravado na API de resultados de teste
    m_state = Tester_Main_Device::State::ReadXML;
}

void Tester_Main_Device::qrCodeHandler(QString qrCode)
{
    m_qrCode = qrCode;
    // Lote e série são sempre os 10 primeiros caracteres
    m_loteSerie = qrCode.left(10);
    // Produto pode ter um tamanho variável, então verificamos a presença
    QString produto = qrCode.mid(10);

    if (produto.startsWith("FT700PLUS B")) {
        m_produto = "FT700PLUS B";
        m_idioma = qrCode.mid(22, 2);  // Idioma começa na posição 22
    }
    else if (produto.startsWith("FT700 B")) {
        m_produto = "FT700 B";
        m_idioma = qrCode.mid(18, 2);  // Idioma começa na posição 18
    }
    else if (produto.startsWith("FT700PLUS")) {
        m_produto = "FT700PLUS";
        m_idioma = qrCode.mid(18, 2);  // Idioma começa na posição 18
    }
    else if (produto.startsWith("FT700")) {
        m_produto = "FT700";
        m_idioma = qrCode.mid(15, 2);  // Idioma começa na posição 15
    }
    else {
        // Se não houver produto, assume que só tem o lote, série e idioma
        m_produto = "";
        m_idioma = qrCode.mid(10, 2);  // Idioma começa na posição 10
    }
    // Dividindo lote e série
    m_lote = m_loteSerie.left(7);
    m_serie = m_loteSerie.right(3);
    // Atualizando o estado
    m_state = Tester_Main_Device::State::ReadQRCode;
}
