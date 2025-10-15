#ifndef TEST_FTINTERNALSOURCEVERIFY_INTERFACE3V8_H
#define TEST_FTINTERNALSOURCEVERIFY_INTERFACE3V8_H

/****************************************************************************************/
/*======================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DAS FONTES INTERNAS DA FT700 **********/
/*======================================================================================*/
/****************************************************************************************/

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


class Test_FTInternalSourceVerify_Interface3V8 : public Output_Data
{
    Q_OBJECT

public:
    Test_FTInternalSourceVerify_Interface3V8(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                Process_Controller* processCtrl,
                                FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                QVector<TestResult*>& testResultList,
                                TestResult_Controller *testResultController);

    // ITest
    bool Timming_Proc(void) override;

    QVector<FT_Prot_V2_Packet> RxPackets;

private:
    enum State {
        Start,
        TurnOnECU,
        WaitECUTurnOn,
        SetChannel,
        ChannelValidation,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum OnOffEnum
    {
        OFF = 0x0,
        ON = 0x1,
    };

    enum TurnOnECUEnum
    {
        ECU = 0x1,
    };

    enum ECUVoltages
    {
        Voltage_1 = 1,      //12V
        Voltage_2 = 2,      //12V
        Voltage_3 = 3,      //5V
        Voltage_4 = 4,      //3V8
        Voltage_5 = 5,      //5V
        Voltage_6 = 6,      //1V25
        Voltage_7 = 7,      //1V8
        Voltage_8 = 8,      //3V3
        Voltage_9 = 9,      //5V
        Voltage_10 = 10,    //2V5
        Voltage_11 = 11,    //1V
        Voltage_12 = 12,    //1V8
    };

    struct channelResult
    {
        int channel;
        float voltage;
    };

    struct testerConfig
    {
        uint8_t outputState;
    };

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    channelResult readReponse(FT_Prot_V2_Requests* m_request);

    State m_state;

    int m_TimeStamp;
    int m_Channel;
    int m_errorCounter;

    FT_Prot_V2_Requests m_request;
    Payload_ID m_ID;
    Process_Controller* m_processCtrl;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData* m_ProtDataTester;
    QVector<FT_Prot_V2_Comm*> m_protocolTesterVector;
    testerConfig m_testerConfig;

    QVector<channelResult> m_channelResult;

    bool testPass;

    QVector<TestResult*>& m_testResultList;

    TestResult m_testResult;

    TestResult_Controller* m_TestResultController;

signals:
    void Signal_FTInternalSourceVerify_Start();
    void Signal_FTInternalSourceVerify_End();
    void Signal_FTInternalSourceVerify_ChannelChange();
    void Signal_FTInternalSourceVerify_Pass();
    void Signal_FTInternalSourceVerify_Fail();

public slots:
    void slot_CancelButtonClicked();
};

#endif // TEST_FTINTERNALSOURCEVERIFY_INTERFACE3V8_H
