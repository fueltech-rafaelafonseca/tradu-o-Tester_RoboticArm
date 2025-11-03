#ifndef TEST_FTSENSORINPUTVERIFY_PHASEINDUCTIVEDIFFERENTIAL_H
#define TEST_FTSENSORINPUTVERIFY_PHASEINDUCTIVEDIFFERENTIAL_H

/*********************************************************************************************************************************/
/*===============================================================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DE SINAL DE FASE INDUTIVO DIFERENCIAL NAS ENTRADAS DE SENSOR DA FT700 **********/
/*===============================================================================================================================*/
/*********************************************************************************************************************************/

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

class Test_FTSensorInputVerify_PhaseInductiveDifferential : public Sensor_Data
{
    Q_OBJECT

public:
    Test_FTSensorInputVerify_PhaseInductiveDifferential(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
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
        SetTesterLowSpeedHighAmplitude,
        SetTesterLowSpeedLowAmplitude,
        SetTesterHighSpeedHighAmplitude,
        SetTesterHighSpeedLowAmplitude,
        SendInfoToVCU,
        WaitVCU,
        WaitTester,
        TestValidation,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum Test_State
    {
        LowSpeedHighAmplitude,
        LowSpeedLowAmplitude,
        HighSpeedHighAmplitude,
        HighSpeedLowAmplitude
    };

    typedef struct
    {
        uint8_t phonic;
        uint8_t phase;
        uint8_t acLevel;
        uint8_t dcLevel;
        uint8_t rpm;
    }testerConfig;

    typedef struct
    {
        uint8_t testType;
        uint8_t signalType;
        uint8_t frequency;
        uint8_t acLevel;
        uint8_t dcLevel;
    }ECUConfig;

    typedef struct
    {
        uint8_t testType;
        uint8_t signalType;
        uint8_t signalState;
        float frequencyValue;
    } VCUtestResponse;

    enum signalTypeEnum
    {
        OFF = 0x0,
        Indutive_Single = 0x1,
        Indutive_Differential = 0x2,
        Hall = 0x3
    };

    enum acLevelEnum
    {
        AC_1V0 = 0x0,
        AC_2V5 = 0x1,
        AC_5V0 = 0x2
    };

    enum dcLevelEnum
    {
        DC_NEG_5V0 = 0x0,
        DC_NEG_2V5 = 0x1,
        DC_NEG_1V0 = 0x2,
        DC_NEG_0V5 = 0x3,
        DC_NEG_0V25 = 0x4,
        DC_0V = 0x5,
        DC_POS_0V1 = 0x6,
        DC_POS_0V21 = 0x7,
        DC_POS_0V25 = 0x8,
        DC_POS_0V5 = 0x9,
        DC_POS_1V0 = 0xA,
        DC_POS_2V5 = 0xB,
        DC_POS_5V0 = 0xC
    };

    enum rpmEnum
    {
        Extra_Low = 0x0,
        Low = 0x1,
        High = 0x2
    };

    enum testTypeEnum
    {
        Phonic,
        Phase,
        VR
    };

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
    void Signal_FTSensorInputVerify_PhaseInductiveDifferential_Start();
    void Signal_FTSensorInputVerify_PhaseInductiveDifferential_End();
    void Signal_FTSensorInputVerify_PhaseInductiveDifferential_Pass();
    void Signal_FTSensorInputVerify_PhaseInductiveDifferential_Fail();

public slots:
    void slot_CancelButtonClicked();

};

#endif // TEST_FTSENSORINPUTVERIFY_PHASEINDUCTIVEDIFFERENTIAL_H
