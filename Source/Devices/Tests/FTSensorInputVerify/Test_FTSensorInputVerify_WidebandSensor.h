#ifndef TEST_FTSENSORINPUTVERIFY_WIDEBANDSENSOR_H
#define TEST_FTSENSORINPUTVERIFY_WIDEBANDSENSOR_H

/***********************************************************************************************/
/*=============================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DA ENTRADA DE SONDA LAMBDA DA FT700 **********/
/*=============================================================================================*/
/***********************************************************************************************/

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

class Test_FTSensorInputVerify_WidebandSensor : public Sensor_Data
{
    Q_OBJECT

public:
    Test_FTSensorInputVerify_WidebandSensor(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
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
        SetWidebandType,
        SetLambaValue,
        WaitTester,
        SendInfoToVCU,
        WaitVCU,
        ChannelValidation,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum WideBandState
    {
        LSU_State,
        NTK_State
    };

    enum LambdaValueState
    {
        Poor_State,
        Stoichiometry_State,
        Rich_State
    };

    enum LambdaValueEnum
    {
        Poor = 0x1,
        Stoichiometry = 0x2,
        Rich = 0x3
    };

    enum WideBandTypeEnum
    {
        LSU = 0x0,
        NTK = 0x1
    };

    struct ECUConfig
    {
        uint8_t widebandType;
    };

    struct testerConfig
    {
        uint8_t widebandType;
        uint8_t lambdaValue;
    };

    struct VCUtestResponse
    {
        float lambdaValue;
        uint8_t isValid;
    };

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    VCUtestResponse readReponse(FT_Prot_V2_Requests* m_request);

    State m_state;

    WideBandState m_wideband_state;

    LambdaValueState m_lambdaValue_state;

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
    void Signal_FTSensorInputVerify_WidebandSensor_Start();
    void Signal_FTSensorInputVerify_WidebandSensor_End();
    void Signal_FTSensorInputVerify_WidebandSensor_ChannelChange();
    void Signal_FTSensorInputVerify_WidebandSensor_Pass();
    void Signal_FTSensorInputVerify_WidebandSensor_Fail();

public slots:
    void slot_CancelButtonClicked();
};

#endif // TEST_FTSENSORINPUTVERIFY_WIDEBANDSENSOR_H
