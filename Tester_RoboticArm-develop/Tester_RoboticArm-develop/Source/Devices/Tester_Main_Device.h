#ifndef TESTER_MAIN_DEVICE_H
#define TESTER_MAIN_DEVICE_H

#include "IDevice.h"
#include "./FT_Prot_V2/FT_Prot_V2_Comm.h"
#include "./FT_Prot_V2/FT_Prot_V2_Requests.h"
#include "./Payloads/Payload_ID.h"
#include <QIODevice>
#include <QDateTime>
#include <QDir>
#include <QCoreApplication>
#include "Network/SerialCommunicationFT.h"
#include "Network/SerialCommunication.h"
#include "ITest.h"
#include "TestResult.h"
#include "XMLReader.h"
#include "Processes/Process_Base.h"
#include "Processes/Sync_Process.h"
#include "Processes/Process_Controller.h"
#include "Processes/Connect_Process.h"
#include "QTimer"
#include "qserialportinfo.h"
#include "qtcpsocket.h"
#include "TestResult_Controller.h"
#include "Configuration_Controller.h"
#include "Device_Info.h"
#include "SerialConnection_Controller.h"
#include "DataConverters.h"


class Tester_Main_Device : public QObject, public IDevice
{
    Q_OBJECT
    Q_INTERFACES(IDevice)

public:
    Tester_Main_Device(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                       Process_Controller* processCtrl,
                       QVector<Test_Base*>& testList,
                       QVector<TestResult*>& testResult,
                       TestResult_Controller *testResultController,
                       Configuration_Controller *configController,
                       SerialConnection_Controller *serialConnectionController,
                       SerialCommunication *serialCommunication,
                       QList<QSerialPortInfo>* serialInfo,
                       QObject *parent = nullptr);

    // IDevice
    void Timming_Proc(void) override;
    IProtocol* Protocol(void) override;

    QVector<FT_Prot_V2_Packet> RxPackets;

    SerialCommunicationFT* SerialCommunicationFT_Get();

private:

    enum State
    {
        ProtRegisterTester,
        ReadQRCode,
        TurnONVCU,
        WaitSerialConnection,
        ProtRegiterVCU,
        GetSerial,
        SerialVerification,
        WriteSerial,
        WaitVCU,
        ReadXML,
        Idle,
        StartTest,
        ExecTest,
        FinishedTest
    };

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    State m_state;
    QVector<FT_Prot_V2_Comm*> m_protocolTesterVector;
    FT_Prot_V2_Comm* m_protocolTester;    
    int m_TimeStamp;
    FT_Prot_V2_Requests m_request;
    Payload_ID m_ID;
    Process_Controller* m_processCtrl;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData m_ProtDataTester;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData m_ProtDataECU;
    QVector<Test_Base*>& m_testList;
    int m_testIndex;
    int m_partialTestIndex;
    Test_Base* m_test;

    QVector<TestResult*>& m_testResultList;

    qint64 m_TimeRef;

    bool m_completeTest = false;
    bool m_anyTestFail = false;

    bool m_execOnlyA = false;
    bool m_execOnlyB = false;

    bool m_tryConnectionFT = true;
    bool m_serialFTFirstConnect = false;

    float m_testListLength;
    float m_progressBarValue;
    float m_partialTestProgressBarValue;
    float m_numberOfSelected;
    float m_secondProgressBarValue;

    char m_messageToRobot;

    XMLReader m_reader;

    float numberOfSelectedTests(QVector<Test_Base*>& testList);

    QString m_loteSerie;
    QString m_lote;
    QString m_serie;
    QString m_produto;
    QString m_idioma;
    QString m_testerId;
    QString m_qrCode;
    QByteArray m_qrCode_Array;
    QByteArray m_serialNumber;
    QByteArray m_noSerial;

    FT_Prot_V2_Comm* m_ECU_Prot;
    FT_Prot_V2_Comm* m_Interface_Prot;
    SerialCommunicationFT m_serialCommunication_FT;
    QTimer m_trySerialConnection;
    void serialConnected(void);
    void serialConnection(void);

    TestResult_Controller* m_TestResultController;

    Configuration_Controller* m_configController;

    SerialConnection_Controller* m_serialConnectionController;

    TestResult m_testResult;

    SerialCommunication* m_serialCommunication;

    QList<QSerialPortInfo> *m_serialInfo;

    QString m_FT700COMPortName;

public slots:
    void slot_TestMachine_Start();
    bool slot_CompleteTest();
    void slot_TestMachine_Reset();
    void slot_TestMachine_Finished();
    void slot_TestMachine_NewProduct();
    void slot_serialConfirm();
    void slot_serialDecline();

    void qrCodeHandler(QString qrCode);

signals:
    bool signal_TestMachine_Start();
    bool signal_TestMachine_End();
    void testListReady(QVector<Test_Base*>& testList);
    void sendMessageToTextBox(QString message);
    void testStateUpdate(Test_Base::TestStateEnum testState, QString groupName, QString name);
    void channelListUpdate(QString channel, QString groupName, QString name, QString errorDescription);
    void setProgressBarValue(float value);
    void setPartialTestProgressBarValue(float value);
    void setSecondProgressBarValue(float value);
    void groupStateReset();
    void testExecFinished();

    void signal_CancelButtonClicked();
    void cancelButtonEnableSet(bool enable);
    void setCancelButtonOpacity(float opacity);

    void newProtocol(FT_Prot_V2_Comm *protocol);

    void callProductScreen();
    void callSerialScreen();

    void changeColors(bool anyFail);
    void resetColors();

    void serialFTConnectionExists();

    void sendCOMPortToFT700(QString port);
    void setChangeIconCOMFT700(bool connected);

    void sendTextToSerialNumber(QString serial);
    void sendTextToQrCode(QString qrCode);

    void sendInfoMsg(QString message);

    void startButtonVisibleChanged(bool visible);
};

#endif // TESTER_MAIN_DEVICE_H
