#ifndef TEST_FTSENSORINPUTVERIFY_MAP_H
#define TEST_FTSENSORINPUTVERIFY_MAP_H

/*********************************************************************************/
/*===============================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTE DO SENSOR MAP DA FT700 **********/
/*===============================================================================*/
/*********************************************************************************/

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

class Test_FTSensorInputVerify_MAP : public Sensor_Data
{
    Q_OBJECT

public:
    Test_FTSensorInputVerify_MAP(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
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
        SetPressure,
        WaitPressure,
        SendInfoToVCU,
        WaitVCU,
        PressureValidation,
        TurnOFFPump,
        TurnOFFPumpTest,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum PressureState
    {
        Positive,
        Negative
    };

    enum TestTypeEnum
    {
        PositivePressure = 0x0,
        NegativePressure = 0x1,
        TurnOFF = 0x2
    };

    enum PeripheralEnum
    {
        MAP = 0x01
    };

    struct testerConfig
    {
        uint8_t testType;
    };

    struct ECUConfig
    {
        uint16_t peripheral;
    };

    struct VCUTestResponse
    {        
        float readValue;
        uint8_t result;
    };

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    VCUTestResponse readReponse(FT_Prot_V2_Requests* m_request);

    State m_state;

    PressureState m_pressureState;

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

    QVector<VCUTestResponse> m_VCUtestResponse;

    bool testPass;

    bool m_configFinished;

    QVector<TestResult*>& m_testResultList;

    TestResult m_testResult;

    TestResult_Controller* m_TestResultController;

    float m_secondProgressBarValue;

signals:
    void Signal_FTSensorInputVerify_MAP_Start();
    void Signal_FTSensorInputVerify_MAP_End();
    void Signal_FTSensorInputVerify_MAP_PressureChange();
    void Signal_FTSensorInputVerify_MAP_Pass();
    void Signal_FTSensorInputVerify_MAP_Fail();

public slots:
    void slot_CancelButtonClicked();
};

#endif // TEST_FTSENSORINPUTVERIFY_MAP_H
