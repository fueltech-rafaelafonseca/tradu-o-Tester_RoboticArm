#ifndef TEST_FTDIGITALOUTPUTVERIFY_HBRIDGE_TRISTATEDIODE_H
#define TEST_FTDIGITALOUTPUTVERIFY_HBRIDGE_TRISTATEDIODE_H

/***************************************************************************************************************/
/*=============================================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DO DIODO DE TRISTATE DAS SAÍDAS DE PONTE H DA FT700 **********/
/*=============================================================================================================*/
/***************************************************************************************************************/

#include "ITest.h"
#include "./FT_Prot_V2/FT_Prot_V2_Comm.h"
#include "./FT_Prot_V2/FT_Prot_V2_Requests.h"
#include "./Payloads/Payload_ID.h"
#include <QIODevice>
#include <QDateTime>

#include "Processes/Process_Base.h"
#include "Processes/Sync_Process.h"
#include "Processes/Process_Controller.h"
#include "DataConverters.h"
#include "TestResult.h"
#include "TestResult_Controller.h"

class Test_FTDigitalOutputVerify_HBridge_TriStateDiode : public Output_Data
{
    Q_OBJECT

public:
    Test_FTDigitalOutputVerify_HBridge_TriStateDiode(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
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
        SetECUChannel,
        WaitECU,
        DisableHBridge,
        WaitECUDisable,
        SetTesterChannel,
        PeakDetection,
        EnableHBridge,
        TurnOffECUChannel,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum outputTypeEnum
    {
        Ignition = 0x0,
        Injection = 0x1,
        HBridge = 0x2
    };

    enum pullUpState
    {
        PU_PD_Low = 0x0,
        PU_High = 0x1,
        PD_High = 0x2,
        PU_PD_High = 0x3
    };

    enum loadTypeEnum
    {
        Resistive = 0x0,
        Inductive = 0x1,
        Capacitive = 0x2
    };

    enum OnOff
    {
        OFF = 0x0,
        ON = 0x1,
    };

    enum generalEnable
    {
        Disable = 0x0,
        Enable = 0x1
    };

    enum TrueOrFalse
    {
        False = 0x0,
        True = 0x1
    };

    typedef struct
    {
        int channel;
        float voltage;
    }channelResult;

    typedef struct
    {
        uint8_t outputType;
        uint8_t port;
        uint8_t pullUpDn;
        uint8_t loadType;
        uint8_t testerHBState;
    }testerConfig;

    typedef struct
    {
        uint8_t outputType;
        uint8_t port;
        uint8_t outputState;
        uint8_t pullUpDn;
        uint16_t PWMFreq;
        uint16_t PWMDuty;
        uint8_t generalEnable;
        uint8_t disableOthers;
    }ECUConfig;

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    channelResult readReponse(FT_Prot_V2_Requests* m_request);

    State m_state;

    int m_Channel;
    int m_ChannelECU;
    int m_errorCounter;
    QVector<FT_Prot_V2_Comm*> m_protocolTesterVector;
    FT_Prot_V2_Comm* m_protocolECU;
    int m_TimeStamp;
    FT_Prot_V2_Requests m_request;
    Payload_ID m_ID;
    Process_Controller* m_processCtrl;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData* m_ProtDataTester;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData* m_ProtDataECU;

    ECUConfig m_ECUConfig;

    testerConfig m_testerConfig;

    QVector<channelResult> m_channelResult;

    bool testPass;

    bool m_configFinished;

    QVector<TestResult*>& m_testResultList;

    TestResult m_testResult;

    TestResult_Controller* m_TestResultController;

signals:
    void Signal_FTDigitalOutputVerify_HBridge_TriStateDiode_Start();
    void Signal_FTDigitalOutputVerify_HBridge_TriStateDiode_End();
    void Signal_FTDigitalOutputVerify_HBridge_TriStateDiode_ChannelChange();
    void Signal_FTDigitalOutputVerify_HBridge_TriStateDiode_Pass();
    void Signal_FTDigitalOutputVerify_HBridge_TriStateDiode_Fail();

public slots:
    void slot_CancelButtonClicked();
};

#endif // TEST_FTDIGITALOUTPUTVERIFY_HBRIDGE_TRISTATEDIODE_H
