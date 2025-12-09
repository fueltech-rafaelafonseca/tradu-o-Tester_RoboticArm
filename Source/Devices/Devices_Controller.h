#ifndef DEVICES_CONTROLLER_H
#define DEVICES_CONTROLLER_H

#include "IDevice.h"
#include "ITest.h"
#include <QObject>
#include <QTimer>
#include <QThread>
#include <QMutex>
// #include "Network/ComPortsList.h"
// #include "Network/SerialCommunicationFT.h"
#include "Tester_Main_Device.h"
#include "Network/TCP_Server.h"
#include "TestResult.h"
#include "TestResult_Controller.h"
#include "Configuration_Controller.h"
// #include "Processes/Connect_Process.h"
#include "Network/SerialCommunication.h"
#include "SerialConnection_Controller.h"


class Devices_Controller : public QObject
{
    Q_OBJECT
public:

    explicit Devices_Controller(TestResult_Controller       *testResultController,
                                Configuration_Controller    *configController,
                                SerialConnection_Controller *serialConnectionController,
                                QObject                     *parent = nullptr);

    Tester_Main_Device* Tester_Get();

    SerialCommunication* SerialCommunication_Get();

    Configuration_Controller* ConfigController_Get();

    QVector<Test_Base*>& Tests_List_Get();

    void SerialNewConnectionHandler();


private:

    void run(void);
    void checkCOMPorts(void);
    void tryConnection(void);

    // void onTCPNewConnectionHandler(qintptr socketDescriptor);

    bool ConnectionExists(const QHostAddress &senderIp, int senderPort) const;
    void disconnectedHandler(void);
    void connectionErrorHandler(QAbstractSocket::SocketError socketError);
    void removeConnection(QIODevice* connection);

    void sendQrCodeToBackEnd(QString qrCode);

    void newProtocolHandler(FT_Prot_V2_Comm *protocol);

    void checkTcpClientStatus();

    FT_Prot_V2_Comm* m_Tester_Prot;

    QVector<FT_Prot_V2_Comm*> m_Tester_Prot_Vec;

    QVector<IDevice*> m_devices;
    QVector<IProtocol*> m_protocols;

    QTimer m_worker;
    QTimer m_checkCOMPorts;
    QTimer m_tryConnection;

    Tester_Main_Device* m_Tester;
    TCP_Server* m_tcpServer;

    QVector<Test_Base*> m_testsList;

    QVector<TestResult*> m_testResultList;

    TestResult_Controller* m_TestResultController;

    Configuration_Controller* m_ConfigController;

    SerialConnection_Controller* m_SerialConnectionController;

    TestResult m_testResult;

    Process_Controller m_processCtrl;

    QList<QTcpSocket*> m_connectedClients;

    SerialCommunication m_serialCommunication;

    QList<QSerialPortInfo> m_serialInfo;

    QString m_RobotCOMPortName;

    void m_reconnectRobotSerialPort();

signals:
    void onECUConnection();
    void testListReady(QVector<Test_Base*>& testsList);
    void sendMessageToTextBox(QString message);
    void testStateUpdate(Test_Base::TestStateEnum testState, QString groupName, QString name);
    void channelListUpdate(QString channel, QString groupName, QString name, QString errorDescription);
    void setProgressBarValue(float value);
    void setPartialTestProgressBarValue(float value);
    void testExecFinished();
    void groupStateReset();
    void callProductScreen();
    void callSerialScreen();
    void setSecondProgressBarValue(float value);
    void changeColors(bool anyFail);
    void resetColors();
    void tcpConnectionExists();
    void apiStatusChanged(bool status);

    void serialConnectionExists();
    void sendCOMPortToRobotText(QString port);
    void sendCOMPortToFT700(QString port);
    void setChangeIconCOMRobot(bool connected);
    void setChangeIconCOMFT700(bool connected);
    void sendTextToSerialNumber(QString serial);
    void sendTextToQrCode(QString qrCode);
    void startButtonVisibleChanged(bool visible);
    void sendInfoMsg(QString message);
    void setCancelButtonEnable(bool enable);
    void setCancelButtonOpacity(float opacity);
};
#endif // DEVICES_CONTROLLER_H
