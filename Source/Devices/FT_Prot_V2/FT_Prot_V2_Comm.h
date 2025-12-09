#ifndef FT_PROT_V2_COMM_H
#define FT_PROT_V2_COMM_H

#include <QObject>
#include <QIODevice>
#include <QVector>
#include <QQueue>
#include "IProtocol.h"
#include "FT_Prot_V2.h"
#include "FT_Prot_V2_Requests.h"
#include "FT_Prot_V2_Packet.h"
#include "IDevice.h"
#include <QtCore/QRandomGenerator>

class FT_Prot_V2_Comm : public QObject, public FT_Prot_V2, public IProtocol
{
    Q_OBJECT
    Q_INTERFACES(IProtocol)
public:

    typedef struct
    {
        uint8_t destiny;
    }FT_Prot_V2_DevData;

    explicit FT_Prot_V2_Comm(IDevice::Devices source,
                             QIODevice* connection,
                             QAbstractSocket* socket,
                             QObject *parent = nullptr);

    //------------------------------------------------------------------------------------------------------------------
    // comandos
    //------------------------------------------------------------------------------------------------------------------

    // Grupo 0x00
    bool ID_Request(FT_Prot_V2_DevData* data, FT_Prot_V2_Requests* request);

    //bool FunctionData_Request(FT_Prot_V2_DevData* data, uint16_t FncID, Adjust& adjust, FT_Prot_V2_Requests* request);

    //Grupo 0x0C - Placas Testadoras
    bool Tester_TurnOnOff(FT_Prot_V2_DevData* data, uint8_t command, uint8_t channel, FT_Prot_V2_Requests* request);
    bool Tester_FTInternalSourcesVerify(FT_Prot_V2_DevData* data, uint8_t channel, FT_Prot_V2_Requests* request);
    bool Tester_FTOutputTestConfig(FT_Prot_V2_DevData* data, uint8_t outputType, uint8_t port, uint8_t pullUpDn, uint8_t loadType, uint8_t testerHBState, FT_Prot_V2_Requests* request);
    bool Tester_FTPeakVoltageConfig(FT_Prot_V2_DevData* data, uint8_t outputType, uint8_t port, uint8_t loadType, FT_Prot_V2_Requests* request);
    bool Tester_FTVoltageInputConfig(FT_Prot_V2_DevData* data, uint8_t channel, uint8_t voltageValue, FT_Prot_V2_Requests* request);
    bool Tester_FTFrequencyInputConfig(FT_Prot_V2_DevData* data, uint8_t channel, uint8_t frequencyValue, FT_Prot_V2_Requests* request);
    bool Tester_FTRpmVrInputConfig(FT_Prot_V2_DevData *data, uint8_t phonic, uint8_t phase, uint8_t acLevel, uint8_t dcLevel, uint8_t rpm, FT_Prot_V2_Requests *request);
    bool Tester_FTGearTestConfig(FT_Prot_V2_DevData* data, uint8_t pullDown, uint8_t dcLevel, FT_Prot_V2_Requests* request);
    bool Tester_FTWidebandTestConfig(FT_Prot_V2_DevData* data, uint8_t widebandType, uint8_t lambda, uint8_t channel, FT_Prot_V2_Requests* request);
    bool Tester_FTMapTestConfig(FT_Prot_V2_DevData* data, uint8_t testType, FT_Prot_V2_Requests* request);
    bool Tester_FTAnalogOutputRead(FT_Prot_V2_DevData* data, uint8_t channel, FT_Prot_V2_Requests* request);
    bool Tester_FTAnalogOutputResponseTime(FT_Prot_V2_DevData* data, uint8_t channel, FT_Prot_V2_Requests* request);
    bool Tester_FTEthernetTestConfig(FT_Prot_V2_DevData* data, uint8_t testType, FT_Prot_V2_Requests* request);
    bool Tester_FTCanCommunicationTestConfig(FT_Prot_V2_DevData* data, uint8_t config, uint8_t channel, uint8_t message, FT_Prot_V2_Requests* request);
    bool Tester_FTAudioInTest(FT_Prot_V2_DevData* data, uint8_t frequency, uint8_t channel, FT_Prot_V2_Requests* request);


    // Grupo 0x0D - FT700
    bool Test_RequestVCUData(FT_Prot_V2_DevData* data, FT_Prot_V2_Requests* request);
    bool Test_RequestInputData(FT_Prot_V2_DevData* data, uint16_t port, uint8_t measureType, uint8_t pullUpDn, FT_Prot_V2_Requests* request);
    bool Test_RequestDigitalOutputAct(FT_Prot_V2_DevData* data, uint8_t outputType, uint8_t port, uint8_t outputState, uint8_t pullUpDn, uint16_t pwmFrequency, uint16_t pwmDuty, uint8_t disableOthers, FT_Prot_V2_Requests* request);
    bool Test_RequestDigitalOutputCurrent(FT_Prot_V2_DevData* data, uint8_t outputType, uint8_t outputCurrent, uint8_t port, FT_Prot_V2_Requests* request);
    bool Test_RequestHBridgeEnable(FT_Prot_V2_DevData* data, uint8_t config, FT_Prot_V2_Requests* request);
    bool Test_RequestAnalogOutputAct(FT_Prot_V2_DevData* data, uint8_t port, float outputVoltage, FT_Prot_V2_Requests* request);
    bool Test_RpmPhaseVrTest(FT_Prot_V2_DevData* data, uint8_t testType, uint8_t signalType, float acLevel, float dcLevel, FT_Prot_V2_Requests* request);
    bool Test_GearInputTest(FT_Prot_V2_DevData* data, uint8_t step, FT_Prot_V2_Requests* request);
    bool Test_RequestWiFiTest(FT_Prot_V2_DevData* data, QByteArray SSIDKey, QByteArray password, FT_Prot_V2_Requests* request);
    bool Test_RequestIP(FT_Prot_V2_DevData *data, uint8_t info, FT_Prot_V2_Requests *request);
    bool Test_RequestBluetoothTest(FT_Prot_V2_DevData* data, uint8_t info, FT_Prot_V2_Requests* request);
    bool Test_RequestGPSTest(FT_Prot_V2_DevData* data, uint8_t info, FT_Prot_V2_Requests* request);
    bool Test_RequestInterfaceTest(FT_Prot_V2_DevData* data, uint8_t info, FT_Prot_V2_Requests* request);
    bool Test_RequestMemoryTest(FT_Prot_V2_DevData* data, uint8_t info, FT_Prot_V2_Requests* request);
    bool Test_RequestWidebandTest(FT_Prot_V2_DevData* data, uint8_t widebandType, uint8_t channel, FT_Prot_V2_Requests* request);
    bool Test_RequestMAPSensorTest(FT_Prot_V2_DevData* data, FT_Prot_V2_Requests* request);
    bool Test_RequestAudioOutTest(FT_Prot_V2_DevData* data, uint8_t channel, FT_Prot_V2_Requests* request);
    bool Test_RequestAudioInTest(FT_Prot_V2_DevData* data, uint8_t channel, FT_Prot_V2_Requests* request);
    bool Test_RequestAccelerometerGyroscope(FT_Prot_V2_DevData* data, FT_Prot_V2_Requests* request);
    bool Test_CanCommunication(FT_Prot_V2_DevData* data, uint8_t config, uint8_t channel, uint8_t message, FT_Prot_V2_Requests* request);
    bool Test_RpmPhaseVrTestResponse(FT_Prot_V2_DevData* data, FT_Prot_V2_Requests* request);

    //Grupo 0x04 - Manipulacao da ECU
    bool Set_Serial_Number(FT_Prot_V2_DevData* data, QByteArray qrCode, FT_Prot_V2_Requests* request);

    // IProtocol
    void Timming_Proc(void) override;
    QAbstractSocket* Comm_Socket(void) override;
    QIODevice* Comm_Port(void) override;

    void Register(FT_Prot_V2_DevData* data, IDevice::Devices destiny, void* instance, void(*rxHandler)(void* instance, const FT_Prot_V2_Packet& packet));    
    bool PacketAdd(FT_Prot_V2_Packet* packet);
    bool RequestAdd(FT_Prot_V2_Requests* request, int trys, int timeout);

    void ChangeDestiny(FT_Prot_V2_DevData *data, IDevice::Devices destiny);

    uint16_t GetStamp();

signals:

private:
    bool Start(void);
    void readyReadHandler();
    void requests_Proc(void);
    void packets_Proc(void);

    typedef struct
    {
        void* instance;
        void(*rxHandler)(void* instance, const FT_Prot_V2_Packet& packet);
    } registeredDev_t;

    QIODevice* m_connection;
    QByteArray m_RxBuffer;
    QByteArray m_TxBuffer;
    QVector<FT_Prot_V2_Requests*> m_TxRequests;
    QQueue<FT_Prot_V2_Packet*> m_TxPackets;
    QMap<uint8_t, QVector<registeredDev_t>> m_RegisteredDevices;
    IDevice::Devices m_source;
    uint16_t m_stamp;
    QAbstractSocket* m_socket;

    // int rand = QRandomGenerator::global()->generate() % 5;
    // int fix = 10;
};

#endif // FT_PROT_V2_COMM_H
