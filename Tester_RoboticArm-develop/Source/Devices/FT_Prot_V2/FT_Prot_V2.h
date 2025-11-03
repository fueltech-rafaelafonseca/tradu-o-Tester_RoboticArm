#ifndef FT_PROT_V2_H
#define FT_PROT_V2_H

#include <QVector>
#include <Payloads/Payload_ID.h>
#include "FT_Prot_V2_Requests.h"
#include "FT_Prot_V2_Packet.h"

class FT_Prot_V2
{
public:  

    // Grupo 0x00
   static bool ID_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
//    static bool ID_Response(uint8_t source, uint8_t destiny, uint16_t stamp, Payload_ID& payload, FT_Prot_V2_Packet& packet);

    // Grupo 0x01
//    static bool FunctionData_Command(uint16_t FncID, Adjust& adjust, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);

    // Grupo 0xC0
    static bool Tester_TurnOnOff_Command(uint8_t command, uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTInternalSourceVerify_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTOutputTestConfig_Command(uint8_t outputType, uint8_t port, uint8_t pullUpDn, uint8_t loadType, uint8_t testerHBState, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTVoltageInputConfig_Command(uint8_t outputType, uint8_t port,uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTPeakVoltageInput_Command(uint8_t outputType, uint8_t port, uint8_t loadType, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTFrequencyInputConfig_Command(uint8_t channel, uint8_t frequencyValue, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet); //adicionar número de ciclos
    static bool Tester_FTRpmVrInputConfig_Command(uint8_t phonic, uint8_t phase, uint8_t acLevel, uint8_t dcLevel, uint8_t rpm, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet);
    static bool Tester_FTGearTestConfig_Command(uint8_t pullDown, uint8_t dcLevel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTWidebandTestConfig_Command(uint8_t widebandType, uint8_t lambda, uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTMapTestConfig_Command(uint8_t testType, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTAnalogOutputRead_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTAnalogOutputResponseTime_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet);
    static bool Tester_FTEthernetTestConfig_Command(uint8_t testType, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet);
    static bool Tester_FTCanCommunicationTestConfig_Command(uint8_t config, uint8_t channel, uint8_t message, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Tester_FTAudioInTest_Command(uint8_t frequency, uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);


    //Grupo 0xD0
    static bool Test_Request_VCUData_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_InputData_Command(uint16_t port, uint8_t measureType, uint8_t pullUpDn, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_DigitalOutputAct_Command(uint8_t outputType, uint8_t port, uint8_t outputState, uint8_t pullUpDn, uint16_t pwmFrequency, uint16_t pwmDuty, uint8_t disableOthers, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_DigitalOutputCurrent_Command(uint8_t outputType, uint8_t outputCurrent, uint8_t port, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet);
    static bool Test_Request_HBridgeEnable_Command(uint8_t config, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet);
    static bool Test_Request_AnalogOutputAct_Command(uint8_t port, float outputVoltage, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_RpmPhaseVrTest_Command(uint8_t testType, uint8_t signalType, float acLevel, float dcLevel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet);
    static bool Test_Request_GearInput_Command(uint8_t step, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_WiFiTest_Command(QByteArray SSIDKey, QByteArray password, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_IP_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet);
    static bool Test_Request_BluetoothTest_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet); //verificar se são RBG e adicionar cor.
    static bool Test_Request_GPSTest_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_InterfaceTest_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_MemoryTest_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_WidebandSensor_Command(uint8_t widebandType, uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_MAPSensor_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_AudioOut_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_AudioIn_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_AccelerometerGyroscope_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Request_CanCommunication_Command(uint8_t config, uint8_t channel, uint8_t message, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);
    static bool Test_Response_RpmPhaseVrTest_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);


    //Grupo 0x04
    static bool Set_Serial_Number_Command(QByteArray qrCode, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet);

private:
    static void Packet_Load(FT_Prot_V2_Packet& packet, uint8_t source, uint8_t destiny, uint16_t stamp, uint8_t group, uint8_t cmd);

};

#endif // FT_PROT_V2_H
