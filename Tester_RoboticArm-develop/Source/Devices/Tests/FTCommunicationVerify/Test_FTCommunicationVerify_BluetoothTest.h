#ifndef TEST_FTCOMMUNICATIONVERIFY_BLUETOOTHTEST_H
#define TEST_FTCOMMUNICATIONVERIFY_BLUETOOTHTEST_H

/****************************************************************************************/
/*======================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTE DA CONEXÃO BLUETOOTH DA FT700 **********/
/*======================================================================================*/
/****************************************************************************************/

#include "ITest.h"
#include "./FT_Prot_V2/FT_Prot_V2_Comm.h"
#include "./FT_Prot_V2/FT_Prot_V2_Requests.h"
#include "./Payloads/Payload_ID.h"
#include <QIODevice>
#include <QDateTime>

#include "Processes/Process_Base.h"
#include "Processes/Sync_Process.h"
#include "Processes/Process_Controller.h"
#include "TestResult.h"
#include "TestResult_Controller.h"

class Test_FTCommunicationVerify_BluetoothTest : public Interface_Data
{
    Q_OBJECT

public:
    Test_FTCommunicationVerify_BluetoothTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                             FT_Prot_V2_Comm* protocolECU,
                                             Process_Controller* processCtrl,
                                             FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                             FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                             QVector<TestResult*>& testResultList,
                                             TestResult_Controller *testResultController);

    // ITest
    bool Timming_Proc(void) override;

    QVector<FT_Prot_V2_Packet> RxPackets;

private:
    enum State {
        Start,
        ProtocolConfiguration,
        SendInfoToVCU,
        WaitVCU,
        ConnectionValidation,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum InfoEnum
    {
        StartTest = 0x1
    };

    struct ECUConfig
    {
        uint8_t info;
    };

    struct VCUtestResponse
    {
        uint8_t result;
    };

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    VCUtestResponse readReponse(FT_Prot_V2_Requests* m_request);

    State m_state;

    int m_TimeStamp;
    int m_Channel;
    int m_ChannelECU;
    int m_errorCounter;
    FT_Prot_V2_Requests m_request;
    Payload_ID m_ID;
    Process_Controller* m_processCtrl;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData* m_ProtDataTester;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData* m_ProtDataECU;
    QVector<FT_Prot_V2_Comm*> m_protocolTesterVector;
    FT_Prot_V2_Comm* m_protocolECU;

    QVector<TestResult*>& m_testResultList;

    TestResult m_testResult;

    ECUConfig m_ECUConfig;

    VCUtestResponse m_VCUtestResponse;

    bool testPass;

    bool m_configFinished;

    TestResult_Controller* m_TestResultController;

signals:
    void Signal_FTCommunicationVerify_BluetoothTest_Start();
    void Signal_FTCommunicationVerify_BluetoothTest_End();
    void Signal_FTCommunicationVerify_BluetoothTest_Pass();
    void Signal_FTCommunicationVerify_BluetoothTest_Fail();

public slots:
    void slot_CancelButtonClicked();

};

#endif // TEST_FTCOMMUNICATIONVERIFY_BLUETOOTHTEST_H
