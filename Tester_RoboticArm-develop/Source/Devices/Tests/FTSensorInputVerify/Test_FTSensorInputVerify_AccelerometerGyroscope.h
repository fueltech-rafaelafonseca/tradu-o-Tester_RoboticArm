#ifndef TEST_FTSENSORINPUTVERIFY_ACCELEROMETERGYROSCOPE_H
#define TEST_FTSENSORINPUTVERIFY_ACCELEROMETERGYROSCOPE_H

/*************************************************************************************************/
/*===============================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DE ACELEROMETRO E GIROSCÓPIO DA FT700 **********/
/*===============================================================================================*/
/*************************************************************************************************/

#include "ITest.h"
#include "./FT_Prot_V2/FT_Prot_V2_Comm.h"
#include "./FT_Prot_V2/FT_Prot_V2_Requests.h"
#include "./Payloads/Payload_ID.h"
#include <QIODevice>
#include <QDateTime>
#include "Network/SerialCommunication.h"
#include "Processes/Process_Base.h"
#include "Processes/Sync_Process.h"
#include "Processes/Process_Controller.h"
#include "TestResult.h"
#include "TestResult_Controller.h"
#include "DataConverters.h"

class Test_FTSensorInputVerify_AccelerometerGyroscope : public Interface_Data
{
    Q_OBJECT
public:
    Test_FTSensorInputVerify_AccelerometerGyroscope(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                    FT_Prot_V2_Comm* protocolECU,
                                                    Process_Controller* processCtrl,
                                                    FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                    FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                    QVector<TestResult*>& testResultList,
                                                    TestResult_Controller *testResultController,
                                                    SerialCommunication *serialCommunication);

    // ITest
    bool Timming_Proc(void) override;


    QVector<FT_Prot_V2_Packet> RxPackets;

private:
    enum State
    {
        Start,
        ProtocolConfiguration,
        SendInfoToVCU,
        SetRobotPosition,
        WaitRobot,
        WaitVCU,
        ResultValidation,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Canceled,
        Idle
    };

    enum Axis_State
    {
        ZAxis,
        YAxis,
        XAxis
        // Rest // com 3 eixos
    };

    struct VCUtestResponse
    {
        float x_axis;
        float y_axis;
        float z_axis;
    };

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    VCUtestResponse readReponse(FT_Prot_V2_Requests* m_request);

    State m_state;

    Axis_State m_axis_state;

    qint64 m_TimeRef;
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

    VCUtestResponse m_VCUtestResponse;

    bool testPass;

    bool m_configFinished;

    QVector<TestResult*>& m_testResultList;

    TestResult m_testResult;

    TestResult_Controller* m_TestResultController;

    SerialCommunication *m_serialCommunication;

    char m_messageToRobot;

    float m_secondProgressBarValue;

public slots:
    void slot_CancelButtonClicked();

};

#endif // TEST_FTSENSORINPUTVERIFY_ACCELEROMETERGYROSCOPE_H
