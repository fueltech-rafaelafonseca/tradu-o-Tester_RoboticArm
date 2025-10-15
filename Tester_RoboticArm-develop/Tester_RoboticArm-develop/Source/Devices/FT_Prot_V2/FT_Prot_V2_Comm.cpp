#include "FT_Prot_V2_Comm.h"

FT_Prot_V2_Comm::FT_Prot_V2_Comm(IDevice::Devices source,
                                 QIODevice* connection,
                                 QAbstractSocket* socket,
                                 QObject *parent) :
    QObject(parent),
    m_connection(connection),
    m_TxRequests(40),
    m_TxPackets(),
    m_source(source),
    m_stamp(0),
    m_socket(socket)
{
    m_RxBuffer.reserve(5000);
    m_TxBuffer.reserve(5000);
    connect(m_connection, &QIODevice::readyRead, this, &FT_Prot_V2_Comm::readyReadHandler);
}

void FT_Prot_V2_Comm::Timming_Proc()
{
    if (!m_connection->isOpen())
    {
        Start();
    }
    else
    {
        requests_Proc();
        packets_Proc();
    }
}

QAbstractSocket *FT_Prot_V2_Comm::Comm_Socket()
{
    return m_socket;
}

QIODevice *FT_Prot_V2_Comm::Comm_Port()
{
    return m_connection;
}

void FT_Prot_V2_Comm::Register(FT_Prot_V2_DevData* data, IDevice::Devices destiny, void* instance, void(*rxHandler)(void* instance, const FT_Prot_V2_Packet& packet))
{
    if (data != nullptr)
    {
        data->destiny = destiny;
        if (!m_RegisteredDevices.contains(destiny))
        {
            m_RegisteredDevices.insert(destiny, QVector<registeredDev_t>());
        }
        m_RegisteredDevices[destiny].append({instance, rxHandler});
    }
}

void FT_Prot_V2_Comm::ChangeDestiny(FT_Prot_V2_DevData* data, IDevice::Devices destiny)
{
    if (data != nullptr)
    {
        data->destiny = destiny;
        if (!m_RegisteredDevices.contains(destiny))
        {
            m_RegisteredDevices.insert(destiny, QVector<registeredDev_t>());
        }
    }
}

void FT_Prot_V2_Comm::requests_Proc(void)
{
    for (int _index = 0; _index < m_TxRequests.size(); _index++)
    {
        FT_Prot_V2_Requests* _req = m_TxRequests[_index];
        if (_req != nullptr)
        {
            switch(_req->State)
            {
                case FT_Prot_V2_Requests::Transmiting:
                {
//                    int _offset = 0;
//                    m_TxBuffer.resize(_req->Command.TotalSize());
//                    if (_req->Command.ToStream(m_TxBuffer, _offset))
//                    {
//                        if (m_connection->write(m_TxBuffer) != -1)
//                        {
//                            _req->TimeStamp = QDateTime::currentMSecsSinceEpoch();
//                            _req->State = FT_Prot_V2_Requests::WaitResponse;
//                        }
//                    }
                    if (PacketAdd(&_req->Command))
                    {
                        _req->TimeStamp = QDateTime::currentMSecsSinceEpoch();
                        _req->State = FT_Prot_V2_Requests::WaitResponse;
                    }
                }
                break;

                case FT_Prot_V2_Requests::WaitResponse:
                {
                    if ((QDateTime::currentMSecsSinceEpoch() - _req->TimeStamp ) >= _req->Timeout)
                    {
                        if (++_req->RetryNr >= _req->Retries)
                        {
                            _req->State = FT_Prot_V2_Requests::Finished;
                            _req->isFinished = true;
                            _req->haveError = true;
                            m_TxRequests[_index] = nullptr;
                        }
                        else
                        {
                            _req->State = FT_Prot_V2_Requests::Transmiting;
                        }
                    }
                }
                break;

                case FT_Prot_V2_Requests::ProcResponse:
                {
                    _req->State = FT_Prot_V2_Requests::Finished;
                    _req->isFinished = true;
                    m_TxRequests[_index] = nullptr;
                }
                break;

                case FT_Prot_V2_Requests::Finished:
                {
                    _req->isFinished = true;
                    m_TxRequests[_index] = nullptr;
                }
                break;
            }
        }
    }
}

bool FT_Prot_V2_Comm::PacketAdd(FT_Prot_V2_Packet *packet)
{
    if (m_TxPackets.count() < 40)
    {
        packet->transmited = false;
        m_TxPackets.enqueue(packet);
        return true;
    }
    return false;
}

void FT_Prot_V2_Comm::packets_Proc()
{
    if (m_TxPackets.count())
    {
        int _offset = 0;
        FT_Prot_V2_Packet* _packet = m_TxPackets.head();
        m_TxBuffer.resize(_packet->TotalSize());
        if (_packet->ToStream(m_TxBuffer, _offset))
        {
            if (m_connection->write(m_TxBuffer) != -1)
            {
                _packet->transmited = true;
                m_TxPackets.dequeue();
            }
        }
    }
}

//bool FT_Prot_V2_Comm::FunctionData_Request(FT_Prot_V2_DevData* data, uint16_t FncID, Adjust& adjust, FT_Prot_V2_Requests* request)
//{
//    if (FunctionData_Command(FncID, adjust, m_source, data->destiny, m_stamp++, request->Command))
//    {
//        return RequestAdd(request, 3, 100);
//    }
//    return false;
//}

bool FT_Prot_V2_Comm::ID_Request(FT_Prot_V2_DevData* data, FT_Prot_V2_Requests* request)
{
   ID_Command(m_source, data->destiny, m_stamp++, request->Command);
   return RequestAdd(request, 3, 50);
}

//=============================================================================================================================//
//*****************************************************************************************************************************//
//********************************************* Comandos enviados para o Testador *********************************************//
//=============================================================================================================================//
//*****************************************************************************************************************************//

bool FT_Prot_V2_Comm::Tester_TurnOnOff(FT_Prot_V2_DevData *data, uint8_t command, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Tester_TurnOnOff_Command(command, channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTInternalSourcesVerify(FT_Prot_V2_DevData *data, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Tester_FTInternalSourceVerify_Command(channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTOutputTestConfig(FT_Prot_V2_DevData* data, uint8_t outputType, uint8_t port, uint8_t pullUpDn, uint8_t loadType, uint8_t testerHBState, FT_Prot_V2_Requests* request)
{
    Tester_FTOutputTestConfig_Command(outputType, port, pullUpDn, loadType, testerHBState, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTPeakVoltageConfig(FT_Prot_V2_DevData *data, uint8_t outputType, uint8_t port, uint8_t loadType, FT_Prot_V2_Requests *request)
{
    Tester_FTPeakVoltageInput_Command(outputType, port, loadType, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTVoltageInputConfig(FT_Prot_V2_DevData *data, uint8_t channel, uint8_t voltageValue, FT_Prot_V2_Requests *request)
{
    Tester_FTVoltageInputConfig_Command(channel, voltageValue, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 500);
}

bool FT_Prot_V2_Comm::Tester_FTFrequencyInputConfig(FT_Prot_V2_DevData *data, uint8_t channel, uint8_t frequencyValue, FT_Prot_V2_Requests *request)
{
    Tester_FTFrequencyInputConfig_Command(channel, frequencyValue, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTRpmVrInputConfig(FT_Prot_V2_DevData *data, uint8_t phonic, uint8_t phase, uint8_t acLevel, uint8_t dcLevel, uint8_t rpm, FT_Prot_V2_Requests *request)
{
    Tester_FTRpmVrInputConfig_Command(phonic, phase, acLevel, dcLevel, rpm, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTGearTestConfig(FT_Prot_V2_DevData *data, uint8_t pullDown, uint8_t dcLevel, FT_Prot_V2_Requests *request)
{
    Tester_FTGearTestConfig_Command(pullDown, dcLevel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTWidebandTestConfig(FT_Prot_V2_DevData *data, uint8_t widebandType, uint8_t lambda, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Tester_FTWidebandTestConfig_Command(widebandType, lambda, channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTMapTestConfig(FT_Prot_V2_DevData *data, uint8_t testType, FT_Prot_V2_Requests *request)
{
    Tester_FTMapTestConfig_Command(testType, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTAnalogOutputRead(FT_Prot_V2_DevData *data, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Tester_FTAnalogOutputRead_Command(channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTAnalogOutputResponseTime(FT_Prot_V2_DevData *data, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Tester_FTAnalogOutputResponseTime_Command(channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 11050);
}

bool FT_Prot_V2_Comm::Tester_FTEthernetTestConfig(FT_Prot_V2_DevData *data, uint8_t testType, FT_Prot_V2_Requests *request)
{
    Tester_FTEthernetTestConfig_Command(testType, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTCanCommunicationTestConfig(FT_Prot_V2_DevData *data, uint8_t config, uint8_t channel, uint8_t message, FT_Prot_V2_Requests *request)
{
    Tester_FTCanCommunicationTestConfig_Command(config, channel, message, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Tester_FTAudioInTest(FT_Prot_V2_DevData *data, uint8_t frequency, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Tester_FTAudioInTest_Command(frequency, channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

//========================================================================================================================//
//************************************************************************************************************************//
//********************************************* Comandos enviados para a ECU *********************************************//
//========================================================================================================================//
//************************************************************************************************************************//
bool FT_Prot_V2_Comm::Test_RequestVCUData(FT_Prot_V2_DevData *data, FT_Prot_V2_Requests *request)
{
    Test_Request_VCUData_Command(m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 500);
}

bool FT_Prot_V2_Comm::Test_RequestInputData(FT_Prot_V2_DevData *data, uint16_t port, uint8_t measureType, uint8_t pullUpDn, FT_Prot_V2_Requests* request)
{
    Test_Request_InputData_Command(port, measureType, pullUpDn, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestDigitalOutputAct(FT_Prot_V2_DevData *data, uint8_t outputType, uint8_t port, uint8_t outputState, uint8_t pullUpDn, uint16_t pwmFrequency, uint16_t pwmDuty, uint8_t disableOthers, FT_Prot_V2_Requests *request)
{
    Test_Request_DigitalOutputAct_Command(outputType, port, outputState, pullUpDn, pwmFrequency, pwmDuty, disableOthers, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestDigitalOutputCurrent(FT_Prot_V2_DevData *data, uint8_t outputType, uint8_t outputCurrent, uint8_t port, FT_Prot_V2_Requests *request)
{
    Test_Request_DigitalOutputCurrent_Command(outputType, outputCurrent, port, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestHBridgeEnable(FT_Prot_V2_DevData *data, uint8_t config, FT_Prot_V2_Requests *request)
{
    Test_Request_HBridgeEnable_Command(config, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestAnalogOutputAct(FT_Prot_V2_DevData *data, uint8_t port, float outputVoltage, FT_Prot_V2_Requests *request)
{
    Test_Request_AnalogOutputAct_Command(port, outputVoltage, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RpmPhaseVrTest(FT_Prot_V2_DevData* data, uint8_t testType, uint8_t signalType, float acLevel, float dcLevel, FT_Prot_V2_Requests* request)
{
    Test_Request_RpmPhaseVrTest_Command(testType, signalType, acLevel, dcLevel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_GearInputTest(FT_Prot_V2_DevData* data, uint8_t step, FT_Prot_V2_Requests* request)
{
    Test_Request_GearInput_Command(step, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestWiFiTest(FT_Prot_V2_DevData* data, QByteArray SSIDKey, QByteArray password, FT_Prot_V2_Requests* request)
{
    Test_Request_WiFiTest_Command(SSIDKey, password, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestIP(FT_Prot_V2_DevData *data, uint8_t info, FT_Prot_V2_Requests *request)
{
    Test_Request_IP_Command(info, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestBluetoothTest(FT_Prot_V2_DevData* data, uint8_t info, FT_Prot_V2_Requests* request)
{
    Test_Request_BluetoothTest_Command(info, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestGPSTest(FT_Prot_V2_DevData *data, uint8_t info, FT_Prot_V2_Requests *request)
{
    Test_Request_GPSTest_Command(info, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestInterfaceTest(FT_Prot_V2_DevData *data, uint8_t info, FT_Prot_V2_Requests *request)
{
    Test_Request_InterfaceTest_Command(info, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestMemoryTest(FT_Prot_V2_DevData *data, uint8_t info, FT_Prot_V2_Requests *request)
{
    Test_Request_MemoryTest_Command(info, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestWidebandTest(FT_Prot_V2_DevData *data, uint8_t widebandType, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Test_Request_WidebandSensor_Command(widebandType, channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestMAPSensorTest(FT_Prot_V2_DevData *data, FT_Prot_V2_Requests *request)
{
    Test_Request_MAPSensor_Command(m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestAudioOutTest(FT_Prot_V2_DevData *data, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Test_Request_AudioOut_Command(channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestAudioInTest(FT_Prot_V2_DevData *data, uint8_t channel, FT_Prot_V2_Requests *request)
{
    Test_Request_AudioIn_Command(channel, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RequestAccelerometerGyroscope(FT_Prot_V2_DevData *data, FT_Prot_V2_Requests *request)
{
    Test_Request_AccelerometerGyroscope_Command(m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_CanCommunication(FT_Prot_V2_DevData *data, uint8_t config, uint8_t channel, uint8_t message, FT_Prot_V2_Requests *request)
{
    Test_Request_CanCommunication_Command(config, channel, message, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Test_RpmPhaseVrTestResponse(FT_Prot_V2_DevData *data, FT_Prot_V2_Requests *request)
{
    Test_Response_RpmPhaseVrTest_Command(m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Set_Serial_Number(FT_Prot_V2_DevData *data, QByteArray qrCode, FT_Prot_V2_Requests *request)
{
    Set_Serial_Number_Command(qrCode, m_source, data->destiny, m_stamp++, request->Command);
    return RequestAdd(request, 3, 50);
}

bool FT_Prot_V2_Comm::Start()
{
    return m_connection->open(QIODevice::ReadWrite);
}

bool FT_Prot_V2_Comm::RequestAdd(FT_Prot_V2_Requests *request, int trys, int timeout)
{
    for (int _index = 0; _index < m_TxRequests.size(); _index++)
    {
        if (m_TxRequests[_index] == nullptr)
        {
            request->Reset();
            request->Retries = trys;
            request->Timeout = timeout;
            m_TxRequests[_index] = request;
            // qDebug() << "m_TxRequests[" << _index << "]: " << m_TxRequests[_index] << "\n";
            return true;
        }
    }
    return false;
}


// FT_Prot_V2_Requests FT_Prot_V2_Comm::attRequestVec()
// {
//     return _TxRequest;
// }

uint16_t FT_Prot_V2_Comm::GetStamp()
{
    return m_stamp++;
}

void FT_Prot_V2_Comm::readyReadHandler()
{
//    QIODevice *socket = static_cast<QIODevice*>(sender());

//    while (socket->bytesAvailable() > 0)
//    {
//        m_RxBuffer.append(socket->readAll());
//    }

    while (m_connection->bytesAvailable() > 0)
    {
        m_RxBuffer.append(m_connection->readAll());
    }

    int _pos = 0;
    FT_Prot_V2_Packet _packet;

    // qDebug() << "\nRand: " << rand << "fixo: " << fix;
    // qDebug() << "\nm_RxBuffer: " << m_RxBuffer;
    // qDebug() << "\nm_TxRequests: " << m_TxRequests << "\n";

    while(_packet.FromStream(m_RxBuffer, _pos))
    {           
        if (_packet.Destiny == m_source)
        {
            bool _isReqRx = false;
            if (_packet.isResponse)
            {
                for (int _index = 0; _index < m_TxRequests.size(); _index++)
                {
                    FT_Prot_V2_Requests* _request = m_TxRequests.at(_index);
                    if (_request != nullptr)
                    {
//                        if ((_request->Command.Stamp   == _packet.Stamp) &&
//                            (_request->Command.Group   == _packet.Group) &&
//                            (_request->Command.Command == _packet.Command))
//                        {
                            _request->Response = _packet;
                            _request->State = FT_Prot_V2_Requests::ProcResponse;
                            _isReqRx = true;
                            break;
//                        }
                    }
                }
            }
            if (!_isReqRx)
            {
                if (m_RegisteredDevices.contains(_packet.Source))
                {
                    foreach(const registeredDev_t& dev, m_RegisteredDevices[_packet.Source])
                    {
                        dev.rxHandler(dev.instance, _packet);
                    }
                }
            }
        }
    }
    if (_pos >0)
    {
        m_RxBuffer.remove(0, _pos);
    }
}

