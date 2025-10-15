#include "Test_FTCommunicationVerify_GPSTest.h"

Test_FTCommunicationVerify_GPSTest::Test_FTCommunicationVerify_GPSTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                       FT_Prot_V2_Comm* protocolECU,
                                                                       Process_Controller* processCtrl,
                                                                       FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                       FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                       QVector<TestResult *> &testResultList,
                                                                       TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTCommunicationVerify_GPSTest::State::Start),
    m_TimeStamp(0),
    m_request(),
    m_processCtrl(processCtrl),
    m_ProtDataTester(ProtDataTester),
    m_ProtDataECU(protDataECU),
    m_protocolTesterVector(protocolTesterVec),
    m_protocolECU(protocolECU),
    m_testResultList(testResultList),
    m_TestResultController(testResultController)
{
    m_errorCounter = 0;

    testState = NotTested;
    boardType = Placa_A;

    testPass = false;

    m_configFinished = false;
}

bool Test_FTCommunicationVerify_GPSTest::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_GPSTest::State::Start:
        {
            emit Signal_FTCommunicationVerify_GPSTest_Start();
            m_state = Test_FTCommunicationVerify_GPSTest::State::ProtocolConfiguration;
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::ProtocolConfiguration:
        {
            m_protocolECU->ChangeDestiny(m_ProtDataECU, IDevice::ECU_Control);
            m_configFinished = true;

            if(m_configFinished == true)
            {
                m_state = Test_FTCommunicationVerify_GPSTest::State::SendInfoToVCU;
            }
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::SendInfoToVCU:
        {
            m_ECUConfig.info = StartTest;
            m_protocolECU->Test_RequestGPSTest(m_ProtDataECU, m_ECUConfig.info, &m_request);
            m_state = Test_FTCommunicationVerify_GPSTest::State::WaitVCU;
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTCommunicationVerify_GPSTest::State::LocationValidation;
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::LocationValidation:
        {
            m_VCUtestResponse = readReponse(&m_request);
            testPass = isInLocationRadius(m_VCUtestResponse.latitude, m_VCUtestResponse.longitude, latitude, longitude, radius);
            if(testPass)
            {
                m_state = Test_FTCommunicationVerify_GPSTest::State::SendToOKBuffer;
            }
            else
            {
                m_state = Test_FTCommunicationVerify_GPSTest::State::SendToNOKBuffer;
            }
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::SendToOKBuffer:
        {
            m_state = Test_FTCommunicationVerify_GPSTest::State::End;
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::SendToNOKBuffer:
        {
            m_state = Test_FTCommunicationVerify_GPSTest::State::End;
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::End:
        {
            emit Signal_FTCommunicationVerify_GPSTest_End();
            return true;
            m_state = Test_FTCommunicationVerify_GPSTest::State::Idle;
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::Canceled:
        {
            m_state = Test_FTCommunicationVerify_GPSTest::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTCommunicationVerify_GPSTest::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTCommunicationVerify_GPSTest::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTCommunicationVerify_GPSTest::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_GPSTest* device = static_cast<Test_FTCommunicationVerify_GPSTest*>(instance);
    device->RxPackets.append(packet);
}

Test_FTCommunicationVerify_GPSTest::VCUtestResponse Test_FTCommunicationVerify_GPSTest::readReponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;
    int _latitudeOffset = 0;
    int _longitudeOffset = 4;

    if (!m_request->haveError)
    {
            if (m_ID.FromStream(m_request->Response.Payload))
            {
                _VCUtestResponse.latitude = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _latitudeOffset);
                _VCUtestResponse.longitude = DataConverters::ArrayToFloat_Reversed(m_request->Response.Payload, _longitudeOffset);
            }
    }
    return _VCUtestResponse;
}

bool Test_FTCommunicationVerify_GPSTest::isInLocationRadius(float VCULatitude, float VCULongitude, float TesterLatitude, float TesterLongitude, float radius)
{
    const float EARTH_RADIUS = 6371000; //raio médio da terra em metros

    float _latitude_diff = qDegreesToRadians(TesterLatitude) - qDegreesToRadians(VCULatitude);
    float _longitude_diff = qDegreesToRadians(TesterLongitude) - qDegreesToRadians(VCULongitude);

    float _a = qSin(_latitude_diff / 2.0) * qSin(_latitude_diff / 2.0) + qCos(qDegreesToRadians(VCULatitude)) * qCos(qDegreesToRadians(TesterLatitude)) * qSin(_longitude_diff / 2.0) * qSin(_longitude_diff / 2.0);

    float _c = 2.0 * qAtan2(qSqrt(_a), qSqrt(1.0 - _a));

    float _distance = EARTH_RADIUS * _c;

    if(_distance <= radius)
    {
        qDebug() << "O ponto está dentro do raio desejado.";
        return true;
    }
    else
    {
        qDebug() << "O ponto está fora do raio desejado.";
        return false;
    }
}

void Test_FTCommunicationVerify_GPSTest::slot_CancelButtonClicked()
{
    m_state = Test_FTCommunicationVerify_GPSTest::State::Canceled;
}



