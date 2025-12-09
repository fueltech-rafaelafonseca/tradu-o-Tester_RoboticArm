#ifndef TEST_FTINPUTVERIFY_DIGITALFREQUENCYTEST_H
#define TEST_FTINPUTVERIFY_DIGITALFREQUENCYTEST_H

/**************************************************************************************************/
/*================================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DE ONDA QUADRADA DAS ENTRADAS DA FT700 **********/
/*================================================================================================*/
/**************************************************************************************************/

#include "ITest.h"
#include "./FT_Prot_V2/FT_Prot_V2_Comm.h"
#include "./FT_Prot_V2/FT_Prot_V2_Requests.h"
#include "./Payloads/Payload_ID.h"
#include <QIODevice>
#include <QDateTime>

#include "Processes/Process_Base.h"
#include "Processes/Sync_Process.h"
#include "Processes/Process_Controller.h"
#include "Devices_Controller.h"

#include "DataConverters.h"
#include "TestResult.h"
#include "TestResult_Controller.h"

class Test_FTInputVerify_DigitalFrequencyTest : public Input_Data
{
    Q_OBJECT

public:
    Test_FTInputVerify_DigitalFrequencyTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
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
        SetTesterChannel,
        WaitTester,
        SendInfoToVCU,
        WaitVCU,
        ChannelValidation,
        TurnOFFTesterChannel,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum measureTypeEnum
    {
        Voltage = 0x0,
        Frequency = 0x1,
    };

    enum voltageEnum
    {
        V_0V = 0x0,
        V_2V5 = 0x1,
        V_5V = 0x2
    };

    enum frequencyEnum
    {
        F_0Hz = 0x0,
        F_15kHz = 0x1,
        F_50kHz = 0x2,
        F_160kHz = 0x3,
        F_300kHz = 0x4
    };

    enum pullUpState
    {
        PU_PD_Low = 0x0,
        PU_High = 0x1,
        PD_High = 0x2,
        PU_PD_High = 0x3
    };

    struct testerConfig
    {
        uint8_t voltage;
        uint8_t frequency;
        uint8_t cicles;
    };

    struct ECUConfig
    {
        uint8_t measureType;
        uint8_t pullUpDn;
    };

    struct VCUtestResponse
    {
        int channel;
        uint8_t measureType;
        float voltage;
        float frequency;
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

    ECUConfig m_ECUConfig;

    testerConfig m_testerConfig;

    QVector<VCUtestResponse> m_VCUtestResponse;

    bool m_configFinished;

    bool testPass;

    QVector<TestResult*>& m_testResultList;

    TestResult m_testResult;

    TestResult_Controller* m_TestResultController;

    float m_secondProgressBarValue;

signals:
    void Signal_FTInputVerify_SquareWaveSignal_Start();
    void Signal_FTInputVerify_SquareWaveSignal_End();
    void Signal_FTInputVerify_SquareWaveSignal_ChannelChange();
    void Signal_FTInputVerify_SquareWaveSignal_Pass();
    void Signal_FTInputVerify_SquareWaveSignal_Fail();

public slots:
    void slot_CancelButtonClicked();
};

#endif // TEST_FTINPUTVERIFY_DIGITALFREQUENCYTEST_H
