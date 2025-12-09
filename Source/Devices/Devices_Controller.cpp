#include "Devices_Controller.h"
#include <QDebug>
#include "Tester_Main_Device.h"
#include "qserialportinfo.h"
#include "qtcpsocket.h"


Devices_Controller::Devices_Controller(TestResult_Controller *testResultController, Configuration_Controller *configController, SerialConnection_Controller *serialConnectionController, QObject *parent) :
    QObject(parent),
    m_worker(),
    m_checkCOMPorts(),
    m_TestResultController(testResultController),
    m_ConfigController(configController),
    m_SerialConnectionController(serialConnectionController),
    m_processCtrl()
{
    // m_tcpServer = new TCP_Server(5000, this);
    //connect(m_tcpServer, &TCP_Server::newConnection, this, &Devices_Controller::onTCPNewConnectionHandler);
    connect(&m_serialCommunication, &SerialCommunication::serialConnected, this, &Devices_Controller::SerialNewConnectionHandler);
    connect(&m_worker, &QTimer::timeout, this, &Devices_Controller::run);
    connect(m_TestResultController, &TestResult_Controller::apiOnline, this, &Devices_Controller::apiStatusChanged);
    connect(&m_checkCOMPorts, &QTimer::timeout, this, &Devices_Controller::checkCOMPorts);
    connect(&m_tryConnection, &QTimer::timeout, this, &Devices_Controller::tryConnection);
    // connect(&m_serialCommunication, &SerialCommunication::serialConnected, this, &Devices_Controller::serialConnectedRobot);
    // connect(&m_serialCommunication, &SerialCommunication::serialDisconnected, this, &Devices_Controller::serialDisconnectedRobot);
    m_worker.start(1);
    m_checkCOMPorts.start(1000);
    m_tryConnection.start(1500);
    // m_SerialConnectionController->SetSerialCommuncation(&m_serialCommunication);
}

Tester_Main_Device *Devices_Controller::Tester_Get()
{
    return m_Tester;
}

SerialCommunication *Devices_Controller::SerialCommunication_Get()
{
    return &m_serialCommunication;
}

Configuration_Controller *Devices_Controller::ConfigController_Get()
{
    return m_ConfigController;
}

QVector<Test_Base *>& Devices_Controller::Tests_List_Get()
{
    return m_testsList;
}

void Devices_Controller::run()
{
    foreach(IProtocol* prot, m_protocols)
    {
        prot->Timming_Proc();
    }
    foreach(IDevice* dev, m_devices)
    {
        dev->Timming_Proc();
    }
    //checkTcpClientStatus();
//    qDebug() << m_connectedClients.size();
}

void Devices_Controller::checkCOMPorts()
{
    m_serialInfo = QSerialPortInfo::availablePorts();
    // foreach(const QSerialPortInfo &info, m_serialInfo)
    // {
    //     qDebug() << "Porta COM disponível:" << info.portName() << "\tFabricante: " << info.manufacturer();
    // }
}

void Devices_Controller::tryConnection()
{
    emit sendMessageToTextBox(tr("Conectando no Braço Robótico..."));
    if(!m_serialInfo.isEmpty())
    {
        foreach(const QSerialPortInfo &info, m_serialInfo)
        {
            // qDebug() << "Porta COM disponível:" << info.portName() << "\tFabricante: " << info.manufacturer();
            if(info.manufacturer() == "wch.cn")  // arduino nano
            // if(info.manufacturer() == "Arduino LLC (www.arduino.cc)" || info.manufacturer() == "wch.cn")  // arduino mega ou nano
            {
                m_RobotCOMPortName = info.portName();
                m_serialCommunication.connect(info.portName());
                m_SerialConnectionController->SetSerialCommuncation(&m_serialCommunication);
                qDebug() << "==== Conectou no Braco Robotico ====";
                emit sendMessageToTextBox(tr("Leia o QR Code do Produto ou PCB Para Iniciar o Teste."));
                ;
            }
        }
    }
}


void Devices_Controller::SerialNewConnectionHandler()
{
    // verifica se já não existe
    m_Tester_Prot = new FT_Prot_V2_Comm(IDevice::Interface_Control, &m_serialCommunication, nullptr, this);

    m_Tester_Prot_Vec.append(m_Tester_Prot);

    if(!m_protocols.contains(m_Tester_Prot))
    {
        m_protocols.append(m_Tester_Prot);
    }

    m_Tester = new Tester_Main_Device(m_Tester_Prot_Vec, &m_processCtrl, m_testsList, m_testResultList, m_TestResultController, m_ConfigController, m_SerialConnectionController, &m_serialCommunication, &m_serialInfo, this);

    if(!m_devices.isEmpty())
    {
        m_devices.clear();
    }
    connect(m_Tester, &Tester_Main_Device::testListReady,                   this, &Devices_Controller::testListReady);
    connect(m_Tester, &Tester_Main_Device::sendMessageToTextBox,            this, &Devices_Controller::sendMessageToTextBox);
    connect(m_Tester, &Tester_Main_Device::testStateUpdate,                 this, &Devices_Controller::testStateUpdate);
    connect(m_Tester, &Tester_Main_Device::channelListUpdate,               this, &Devices_Controller::channelListUpdate);
    connect(m_Tester, &Tester_Main_Device::setProgressBarValue,             this, &Devices_Controller::setProgressBarValue);
    connect(m_Tester, &Tester_Main_Device::setPartialTestProgressBarValue,  this, &Devices_Controller::setPartialTestProgressBarValue);
    connect(m_Tester, &Tester_Main_Device::setSecondProgressBarValue,       this, &Devices_Controller::setSecondProgressBarValue);
    connect(m_Tester, &Tester_Main_Device::testExecFinished,                this, &Devices_Controller::testExecFinished);
    connect(m_Tester, &Tester_Main_Device::groupStateReset,                 this, &Devices_Controller::groupStateReset);
    connect(m_Tester, &Tester_Main_Device::newProtocol,                     this, &Devices_Controller::newProtocolHandler);
    connect(m_Tester, &Tester_Main_Device::callProductScreen,               this, &Devices_Controller::callProductScreen);
    connect(m_Tester, &Tester_Main_Device::callSerialScreen,                this, &Devices_Controller::callSerialScreen);
    connect(m_Tester, &Tester_Main_Device::changeColors,                    this, &Devices_Controller::changeColors);
    connect(m_Tester, &Tester_Main_Device::resetColors,                     this, &Devices_Controller::resetColors);
    connect(m_Tester, &Tester_Main_Device::sendCOMPortToFT700,              this, &Devices_Controller::sendCOMPortToFT700);
    connect(m_Tester, &Tester_Main_Device::setChangeIconCOMFT700,           this, &Devices_Controller::setChangeIconCOMFT700);
    connect(m_Tester, &Tester_Main_Device::startButtonVisibleChanged,       this, &Devices_Controller::startButtonVisibleChanged);
    connect(m_Tester, &Tester_Main_Device::sendInfoMsg,                     this, &Devices_Controller::sendInfoMsg);
    connect(m_Tester, &Tester_Main_Device::cancelButtonEnableSet,           this, &Devices_Controller::setCancelButtonEnable);
    connect(m_Tester, &Tester_Main_Device::setCancelButtonOpacity,          this, &Devices_Controller::setCancelButtonOpacity);
    connect(m_Tester, &Tester_Main_Device::sendTextToSerialNumber,          this, &Devices_Controller::sendTextToSerialNumber);
    connect(m_Tester, &Tester_Main_Device::sendTextToQrCode,                this, &Devices_Controller::sendTextToQrCode);
    connect(this,     &Devices_Controller::serialConnectionExists,          m_SerialConnectionController, &SerialConnection_Controller::serialConnectionExists);
    connect(m_SerialConnectionController, &SerialConnection_Controller::serialDisconnected,   this, &Devices_Controller::m_reconnectRobotSerialPort);
    m_devices.append(m_Tester);
    m_tryConnection.stop();
    emit serialConnectionExists();
    emit sendCOMPortToRobotText(m_RobotCOMPortName);
    emit setChangeIconCOMRobot(true);
}

bool Devices_Controller::ConnectionExists(const QHostAddress &senderIp, int senderPort) const
{
    if (senderPort == -1)
    {
        foreach (IProtocol* _prot, m_protocols)
        {
            QAbstractSocket* _socket = _prot->Comm_Socket();
            if (_socket != nullptr)
            {
                if (_socket->peerAddress() == senderIp)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

void Devices_Controller::disconnectedHandler()
{
    if (QTcpSocket* connection = qobject_cast<QTcpSocket*>(sender()))
    {
        removeConnection(connection);
    }
}

void Devices_Controller::connectionErrorHandler(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    qDebug() << socketError;
    if (QTcpSocket* connection = qobject_cast<QTcpSocket*>(sender()))
    {
        Q_UNUSED(connection);
        qDebug() << "Conexão Perdida";
        //removeConnection(connection);
    }
}

void Devices_Controller::removeConnection(QIODevice* connection)
{
    Q_UNUSED(connection);
//    m_connectedClients.removeAt(_count);
}

void Devices_Controller::newProtocolHandler(FT_Prot_V2_Comm *protocol)
{
    m_protocols.append(protocol);
}

void Devices_Controller::checkTcpClientStatus()
{
    for (int _count = 0; _count < m_connectedClients.size(); ++_count)
    {
        QTcpSocket* _clientSocket = m_connectedClients.at(_count);
//        if (_clientSocket->state() == QAbstractSocket::UnconnectedState)
//        {
//            qDebug() << "Client disconnected: " << _clientSocket->peerAddress().toString();
//            m_connectedClients.removeAt(_count);
//        }
        qDebug() << _clientSocket->peerAddress();
        QByteArray testMessage = "Hello, are you there?";
        qint64 bytesWritten = _clientSocket->write(testMessage);
        if (bytesWritten == -1)
        {
            qDebug() << "Error writing to client: " << _clientSocket->peerAddress().toString();
            _clientSocket->close();
            m_connectedClients.removeAt(_count);
        }
        else
        {
            // Aguarda um curto período de tempo para receber uma resposta
            if (_clientSocket->waitForReadyRead(1000)) {
                // O cliente respondeu, a conexão está ativa

            }
            else {
                qDebug() << "Client disconnected: " << _clientSocket->peerAddress().toString();
                _clientSocket->close();
                m_connectedClients.removeAt(_count);
            }
        }
    }
}

void Devices_Controller::m_reconnectRobotSerialPort()
{
    emit setChangeIconCOMRobot(false);
    emit sendCOMPortToRobotText(tr("Conectando..."));
    // m_serialCommunication.disconnect();
    m_tryConnection.start(1500);
}
