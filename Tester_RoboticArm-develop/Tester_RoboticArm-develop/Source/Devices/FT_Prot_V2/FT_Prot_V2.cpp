#include "FT_Prot_V2.h"
#include "DataConverters.h"

bool FT_Prot_V2::ID_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet)
{
   Packet_Load(packet, source, destiny, stamp, 0x00, 0x00);
   return true;
}

//bool FT_Prot_V2::ID_Response(uint8_t source, uint8_t destiny, uint16_t stamp, Payload_ID &payload, FT_Prot_V2_Packet &packet)
//{
//    Packet_Load(packet, source, destiny, stamp, 0x00, 0x00);
//    packet.isResponse = true;
//    payload.ToStream(packet.Payload);
//}

//bool FT_Prot_V2::FunctionData_Command(uint16_t FncID, Adjust& adjust, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
//{

//    Packet_Load(packet, source, destiny, stamp, 0x01, 0x00);
//    if (Translator::Translate_ID(FncID, adjust, packet.Payload))
//    {
//        return true;
//    }
//    return false;
//}


//=============================================================================================================================//
//*****************************************************************************************************************************//
//********************************************* Comandos enviados para o Testador *********************************************//
//=============================================================================================================================//
//*****************************************************************************************************************************//
bool FT_Prot_V2::Tester_TurnOnOff_Command(uint8_t command, uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x00);
    packet.Payload.append(command);
    packet.Payload.append(channel);
    return true;
}

bool FT_Prot_V2::Tester_FTInternalSourceVerify_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x01);
    packet.Payload.append(channel);
    return true;
}

bool FT_Prot_V2::Tester_FTOutputTestConfig_Command(uint8_t outputType, uint8_t port, uint8_t pullUpDn, uint8_t loadType, uint8_t testerHBState, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x02);
    packet.Payload.append(outputType);
    packet.Payload.append(port);
    packet.Payload.append(pullUpDn);
    packet.Payload.append(loadType);
    packet.Payload.append(testerHBState);
    return true;
}

bool FT_Prot_V2::Tester_FTPeakVoltageInput_Command(uint8_t outputType, uint8_t port, uint8_t loadType, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x03);
    packet.Payload.append(outputType);
    packet.Payload.append(port);
    packet.Payload.append(loadType);
    return true;
}

bool FT_Prot_V2::Tester_FTVoltageInputConfig_Command(uint8_t channel, uint8_t voltageValue, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x04);
    packet.Payload.append(channel);
    packet.Payload.append(voltageValue);
    return true;
}

bool FT_Prot_V2::Tester_FTFrequencyInputConfig_Command(uint8_t channel, uint8_t frequencyValue, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x05);
    packet.Payload.append(channel);
    packet.Payload.append(frequencyValue);
    return true;
}

bool FT_Prot_V2::Tester_FTRpmVrInputConfig_Command(uint8_t phonic, uint8_t phase, uint8_t acLevel, uint8_t dcLevel, uint8_t rpm, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x06);
    packet.Payload.append(phonic);
    packet.Payload.append(phase);
    packet.Payload.append(acLevel);
    packet.Payload.append(dcLevel);
    packet.Payload.append(rpm);
    return true;
}

bool FT_Prot_V2::Tester_FTGearTestConfig_Command(uint8_t pullDown, uint8_t dcLevel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x07);
    packet.Payload.append(pullDown);
    packet.Payload.append(dcLevel);
    return true;
}

bool FT_Prot_V2::Tester_FTWidebandTestConfig_Command(uint8_t widebandType, uint8_t lambda, uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x08);
    packet.Payload.append(widebandType);
    packet.Payload.append(lambda);
    packet.Payload.append(channel);
    return true;
}

bool FT_Prot_V2::Tester_FTMapTestConfig_Command(uint8_t testType, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x09);
    packet.Payload.append(testType);
    return true;
}

bool FT_Prot_V2::Tester_FTAnalogOutputRead_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x0A);
    packet.Payload.append(channel);
    return true;
}

bool FT_Prot_V2::Tester_FTAnalogOutputResponseTime_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x0B);
    packet.Payload.append(channel);
    return true;
}

bool FT_Prot_V2::Tester_FTEthernetTestConfig_Command(uint8_t testType, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x0C);
    packet.Payload.append(testType);
    return true;
}

bool FT_Prot_V2::Tester_FTCanCommunicationTestConfig_Command(uint8_t config, uint8_t channel, uint8_t message, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x0D);
    packet.Payload.append(config);
    packet.Payload.append(channel);
    packet.Payload.append(message);
    return true;
}

bool FT_Prot_V2::Tester_FTAudioInTest_Command(uint8_t frequency, uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xC0, 0x0E);
    packet.Payload.append(frequency);
    packet.Payload.append(channel);
    return true;
}

//========================================================================================================================//
//************************************************************************************************************************//
//********************************************* Comandos enviados para a ECU *********************************************//
//========================================================================================================================//
//************************************************************************************************************************//
bool FT_Prot_V2::Test_Request_VCUData_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x00);
    return true;
}

bool FT_Prot_V2::Test_Request_InputData_Command(uint16_t port, uint8_t measureType, uint8_t pullUpDn, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet& packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x01);

    packet.Payload.resize(4);

    DataConverters::UInt16ToArray(port, packet.Payload, 0, true);

    packet.Payload[2] = measureType;
    packet.Payload[3] = pullUpDn;
    return true;
}

bool FT_Prot_V2::Test_Request_DigitalOutputAct_Command(uint8_t outputType, uint8_t port, uint8_t outputState, uint8_t pullUpDn, uint16_t pwmFrequency, uint16_t pwmDuty, uint8_t disableOthers, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x02);

    packet.Payload.resize(9);

    packet.Payload[0] = outputType;
    packet.Payload[1] = port;
    packet.Payload[2] = outputState;
    packet.Payload[3] = pullUpDn;

    DataConverters::UInt16ToArray(pwmFrequency, packet.Payload, 4, false);
    DataConverters::UInt16ToArray(pwmDuty, packet.Payload, 6, false);

    packet.Payload [8] = disableOthers;
    return true;
}

bool FT_Prot_V2::Test_Request_DigitalOutputCurrent_Command(uint8_t outputType, uint8_t outputCurrent, uint8_t port, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x03);
    packet.Payload.append(outputType);
    packet.Payload.append(outputCurrent);
    packet.Payload.append(port);
    return true;
}

bool FT_Prot_V2::Test_Request_HBridgeEnable_Command(uint8_t config, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x04);
    packet.Payload.append(config);
    return true;
}

bool FT_Prot_V2::Test_Request_AnalogOutputAct_Command(uint8_t port, float outputVoltage, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x05);
    packet.Payload.resize(5);
    packet.Payload[0] = port;
    DataConverters::FloatToArray_Reversed(outputVoltage, packet.Payload, 1);
    return true;
}

bool FT_Prot_V2::Test_Request_RpmPhaseVrTest_Command(uint8_t testType, uint8_t signalType, float acLevel, float dcLevel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x06);
    packet.Payload.resize(10);
    packet.Payload[0] = testType;
    packet.Payload[1] = signalType;
    DataConverters::FloatToArray_Reversed(acLevel, packet.Payload, 2);
    DataConverters::FloatToArray_Reversed(dcLevel, packet.Payload, 6);
    return true;
}

bool FT_Prot_V2::Test_Request_GearInput_Command(uint8_t step, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x07);
    packet.Payload.append(step);
    return true;
}

bool FT_Prot_V2::Test_Request_WiFiTest_Command(QByteArray SSIDKey, QByteArray password, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x08);
    packet.Payload.append(SSIDKey);
    packet.Payload.append(password);
    return true;
}

bool FT_Prot_V2::Test_Request_IP_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x09);
    packet.Payload.append(info);
    return true;
}

bool FT_Prot_V2::Test_Request_BluetoothTest_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x0A);
    packet.Payload.append(info);
    return true;
}

bool FT_Prot_V2::Test_Request_GPSTest_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x0B);
    packet.Payload.append(info);
    return true;
}

bool FT_Prot_V2::Test_Request_InterfaceTest_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x0C);
    packet.Payload.append(info);
    return true;
}

bool FT_Prot_V2::Test_Request_MemoryTest_Command(uint8_t info, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x0D);
    packet.Payload.append(info);
    return true;
}

bool FT_Prot_V2::Test_Request_WidebandSensor_Command(uint8_t widebandType, uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x0E);
    packet.Payload.append(widebandType);
    packet.Payload.append(channel);
    return true;
}

bool FT_Prot_V2::Test_Request_MAPSensor_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x0F);
    return true;
}

bool FT_Prot_V2::Test_Request_AudioOut_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x10);
    packet.Payload.append(channel);
    return true;
}

bool FT_Prot_V2::Test_Request_AudioIn_Command(uint8_t channel, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x11);
    packet.Payload.append(channel);
    return true;
}

bool FT_Prot_V2::Test_Request_AccelerometerGyroscope_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x12);
    return true;
}

bool FT_Prot_V2::Test_Request_CanCommunication_Command(uint8_t config, uint8_t channel, uint8_t message, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x13);
    packet.Payload.append(config);
    packet.Payload.append(channel);
    packet.Payload.append(message);
    return true;
}

bool FT_Prot_V2::Test_Response_RpmPhaseVrTest_Command(uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0xD0, 0x14);
    return true;
}

void FT_Prot_V2::Packet_Load(FT_Prot_V2_Packet& packet, uint8_t source, uint8_t destiny, uint16_t stamp, uint8_t group, uint8_t cmd)
{
    packet.Flags = 0;
    packet.Source = source;
    packet.Destiny = destiny;
    packet.Stamp = stamp;
    packet.Group = group;
    packet.Command = cmd;
    packet.isResponse = false;
    packet.Payload.clear();
    packet.transmited = false;
}

//========================================================================================================================//
//************************************************************************************************************************//
//********************************************* Comandos manipulacao da a ECU ********************************************//
//========================================================================================================================//
//************************************************************************************************************************//

bool FT_Prot_V2::Set_Serial_Number_Command(QByteArray qrCode, uint8_t source, uint8_t destiny, uint16_t stamp, FT_Prot_V2_Packet &packet)
{
    Packet_Load(packet, source, destiny, stamp, 0x04, 0x02);
    packet.Payload.append(qrCode);
    return true;
}
