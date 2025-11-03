#ifndef TEST_FTSENSORINPUTVERIFY_GEARCONTROLLER_H
#define TEST_FTSENSORINPUTVERIFY_GEARCONTROLLER_H

/***************************************************************************************************/
/*=================================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DAS ENTRADAS DE GEARCONTROLLER DA FT700 **********/
/*=================================================================================================*/
/***************************************************************************************************/

#include "ITest.h"
#include "./FT_Prot_V2/FT_Prot_V2_Comm.h"
#include "./FT_Prot_V2/FT_Prot_V2_Requests.h"
#include "./Payloads/Payload_ID.h"
#include <QIODevice>
#include <QDateTime>
#include "DataConverters.h"

#include "Processes/Process_Base.h"
#include "Processes/Sync_Process.h"
#include "Processes/Process_Controller.h"
#include "TestResult.h"
#include "TestResult_Controller.h"

class Test_FTSensorInputVerify_GearController : public Sensor_Data
{
    Q_OBJECT

public:
    Test_FTSensorInputVerify_GearController(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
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
    enum State
    {
        Start,
        ProtocolConfiguration,
        SetTesterNoGain,
        SetTesterPositiveGain,
        SetTesterNegativeGain,
        SendInfoToVCU,
        WaitTester,
        WaitVCU,
        TestValidation,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum Test_State
    {
        NoGain,
        PositiveGain,
        NegativeGain
    };

    enum PullDown
    {
        Disconnected = 0x0,
        Connected = 0x1
    };

    enum DC_Level
    {
        DC_2V5 = 0x0,
        DC_Negative = 0x1,
        DC_Positive = 0x2
    };

    enum Peripheral
    {
        Gear = 0x1,
    };

    typedef struct
    {
        uint8_t pullDown;
        uint8_t dcLevel;
    } testerConfig;

    typedef struct
    {
        uint8_t testType;
    } ECUConfig;

    typedef struct
    {
        uint16_t testType;
        uint32_t voltage;
        uint8_t result;
    } VCUtestResponse;

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    VCUtestResponse readReponse(FT_Prot_V2_Requests* m_request);

    State m_state;

    Test_State m_test_state;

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

    ECUConfig m_ECUConfig;

    testerConfig m_testerConfig;

    QVector<VCUtestResponse> m_VCUtestResponse;

    bool testPass;

    bool m_configFinished;

    QVector<TestResult*>& m_testResultList;

    TestResult m_testResult;

    TestResult_Controller* m_TestResultController;

signals:
    void Signal_FTSensorInputVerify_GearController_Start();
    void Signal_FTSensorInputVerify_GearController_End();
    void Signal_FTSensorInputVerify_GearController_Pass();
    void Signal_FTSensorInputVerify_GearController_Fail();

public slots:
    void slot_CancelButtonClicked();
};

#endif // TEST_FTSENSORINPUTVERIFY_GEARCONTROLLER_H
