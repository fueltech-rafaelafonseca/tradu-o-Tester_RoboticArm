#ifndef TEST_FTCOMMUNICATIONVERIFY_VIDEOTEST_H
#define TEST_FTCOMMUNICATIONVERIFY_VIDEOTEST_H

/****************************************************************************************/
/*======================================================================================*/
/********** MÁQUINA DE ESTADOS QUE COMANDA TESTES DA ENTRADA DE VÍDEO DA FT700 **********/
/*======================================================================================*/
/****************************************************************************************/

#include "IDevice.h"
#include "./FT_Prot_V2/FT_Prot_V2_Comm.h"
#include "./FT_Prot_V2/FT_Prot_V2_Requests.h"
#include "./Payloads/Payload_ID.h"
#include <QIODevice>
#include <QDateTime>

#include "Processes/Process_Base.h"
#include "Processes/Sync_Process.h"
#include "Processes/Process_Controller.h"

class Test_FTCommunicationVerify_VideoTest : public QObject, public IDevice
{
    Q_OBJECT
    Q_INTERFACES(IDevice)

public:
    explicit Test_FTCommunicationVerify_VideoTest(FT_Prot_V2_Comm* protocol,
                                                  Process_Controller* processCtrl,
                                                  QObject *parent = nullptr);

    // IDevice
    void Timming_Proc(void) override;
    IProtocol* Protocol(void) override;

    QVector<FT_Prot_V2_Packet> RxPackets;

private:
    enum State {
        Start,
        ChannelValidation,
        SendToOKBuffer,
        SendToNOKBuffer,
        End,
        Idle
    };

    static void rxHandler(void* instance, const FT_Prot_V2_Packet& packet);

    State m_state;
    FT_Prot_V2_Comm* m_protocol;
    int m_TimeStamp;
    FT_Prot_V2_Requests m_request;
    Payload_ID m_ID;
    Process_Controller* m_processCtrl;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData m_ProtData;

signals:
    void Signal_FTCommunicationVerify_VideoTest_Start();
    void Signal_FFTCommunicationVerify_VideoTest_End();
    void Signal_FTCommunicationVerify_VideoTest_Pass();
    void Signal_FTCommunicationVerify_VideoTest_Fail();
};

#endif // TEST_FTCOMMUNICATIONVERIFY_VIDEOTEST_H
