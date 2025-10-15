#ifndef TEST_FTANALOGOUTPUTVERIFY_VALIDATIONVOLTAGE_H
#define TEST_FTANALOGOUTPUTVERIFY_VALIDATIONVOLTAGE_H

/***************************************************************************************************************/
/*=============================================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DE TENSÃO VALIDADORA DAS SAÍDAS ANALÓGICAS DA FT700 **********/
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

class Test_FTAnalogOutputVerify_ValidationVoltage : public Output_Data
{
    Q_OBJECT

public:
    Test_FTAnalogOutputVerify_ValidationVoltage(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                FT_Prot_V2_Comm* protocolECU,
                                                Process_Controller* processCtrl,
                                                FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                QVector<TestResult*> &testResultList,
                                                TestResult_Controller *testResultController);

    // ITest
    bool Timming_Proc(void) override;

    QVector<FT_Prot_V2_Packet> RxPackets;

private:
    enum State
    {
        Start,
        ProtocolConfiguration,
        SetVCUChannel,
        WaitVCU,
        SendInfoToTester,
        WaitTester,
        ChannelValidation,
        TurnOFFChannel,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum VoltageEnum
    {
        V_0V = 0x0,
        V_2V5 = 0x1,
        V_5V = 0x2
    };

    enum TestTypeEnum
    {
        ValidationVoltage = 0x0,
        ResponseTime = 0x1
    };

    struct ECUConfig
    {
        uint8_t testType;
        float voltage;
    };

    struct channelResult
    {
        int channel;
        float voltage;
    };

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    channelResult readReponse(FT_Prot_V2_Requests* m_request);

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

    QVector<channelResult> m_channelResult;

    bool m_configFinished = false;

    bool testPass;

    TestResult_Controller* m_TestResultController;

signals:
    void Signal_FTAnalogOutputVerify_ValidationVoltage_Start();
    void Signal_FTAnalogOutputVerify_ValidationVoltage_End();
    void Signal_FTAnalogOutputVerify_ValidationVoltage_ChannelChange();
    void Signal_FTAnalogOutputVerify_ValidationVoltage_Pass();
    void Signal_FTAnalogOutputVerify_ValidationVoltage_Fail();

public slots:
    void slot_CancelButtonClicked();

};

#endif // TEST_FTANALOGOUTPUTVERIFY_VALIDATIONVOLTAGE_H
