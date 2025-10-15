#include "Test_FTCommunicationVerify_WifiTest.h"

Test_FTCommunicationVerify_WifiTest::Test_FTCommunicationVerify_WifiTest(QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                                                                         FT_Prot_V2_Comm* protocolECU,
                                                                         Process_Controller* processCtrl,
                                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                                                                         FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                                                                         QVector<TestResult *> &testResultList,
                                                                         TestResult_Controller *testResultController) :
    RxPackets(),
    m_state(Test_FTCommunicationVerify_WifiTest::State::Start),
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
    boardType = Placa_B;

    testPass = false;

    m_configFinished = false;

    m_ECUConfig.SSID.resize(32);
    m_ECUConfig.password.resize(32);
}

bool Test_FTCommunicationVerify_WifiTest::Timming_Proc()
{
    switch(m_state)
    {
        case Test_FTCommunicationVerify_WifiTest::State::Start:
        {
            emit Signal_FTCommunicationVerify_WifiTest_Start();
            m_state = Test_FTCommunicationVerify_WifiTest::State::ProtocolConfiguration;
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::ProtocolConfiguration:
        {
            m_protocolECU->ChangeDestiny(m_ProtDataECU, IDevice::ECU_Control);
            m_configFinished = true;

            if(m_configFinished == true)
            {
                m_state = Test_FTCommunicationVerify_WifiTest::State::SendInfoToVCU;
            }
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::SendInfoToVCU:
        {
            m_ECUConfig.SSID = DataConverters::StringToArray(ssid.toStdString());
            m_ECUConfig.password = DataConverters::StringToArray(password.toStdString());
            m_protocolECU->Test_RequestWiFiTest(m_ProtDataECU, m_ECUConfig.SSID, m_ECUConfig.password, &m_request);
            m_state = Test_FTCommunicationVerify_WifiTest::State::WaitVCU;
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::WaitVCU:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTCommunicationVerify_WifiTest::State::ConnectionValidation;
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::ConnectionValidation:
        {
            m_VCUtestResponse = readResponse(&m_request);
            if(m_VCUtestResponse.result == 0x1)
            {
                qDebug() << "VCU conectada ao WiFi";
                m_state = Test_FTCommunicationVerify_WifiTest::State::AskIPToVCU;
            }
            else
            {
                qDebug() << "VCU NÃO conectada ao WiFi";
                m_state = Test_FTCommunicationVerify_WifiTest::State::SendInfoToVCU;
            }
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::AskIPToVCU:
        {
            m_ECUConfig.info = AskIP;
            m_protocolECU->Test_RequestIP(m_ProtDataECU, m_ECUConfig.info, &m_request);
            m_state = Test_FTCommunicationVerify_WifiTest::State::WaitVCUIP;
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::WaitVCUIP:
        {
            if(m_request.isFinished)
            {
                if(!m_request.haveError)
                {
                    m_state = Test_FTCommunicationVerify_WifiTest::State::PingInVCUIP;
                }
            }
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::PingInVCUIP:
        {
            m_IPResponse = readIP(&m_request);
            if(!m_IPResponse.IPv4.isEmpty())
            {
                if(!pingIpAddress(m_IPResponse.IPv4))
                {
                    m_errorCounter++;
                }
            }

            if(!m_IPResponse.IPv6.isEmpty())
            {
                if(!pingIpAddress(m_IPResponse.IPv6))
                {
                    m_errorCounter++;
                }
            }

            if(m_errorCounter > 0)
            {
                m_state = Test_FTCommunicationVerify_WifiTest::State::SendToNOKBuffer;
            }
            else
            {
                m_state = Test_FTCommunicationVerify_WifiTest::State::SendToOKBuffer;
            }
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::SendToOKBuffer:
        {
            m_state = Test_FTCommunicationVerify_WifiTest::State::End;
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::SendToNOKBuffer:
        {
            m_state = Test_FTCommunicationVerify_WifiTest::State::End;
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::End:
        {
            emit Signal_FTCommunicationVerify_WifiTest_End();
            return true;
            m_state = Test_FTCommunicationVerify_WifiTest::State::Idle;
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::Canceled:
        {
            m_state = Test_FTCommunicationVerify_WifiTest::State::Idle;
            m_protocolECU->Test_RequestVCUData(m_ProtDataECU, &m_request);
            emit sendMessageToTextBox("Teste Cancelado.");
            return true;
        }
        break;

        case Test_FTCommunicationVerify_WifiTest::State::Idle:
        {
            testState = NotTested;
            testPass = true;
            m_configFinished = false;
            m_state = Test_FTCommunicationVerify_WifiTest::State::Start;
        }
        break;
    }
    return false;
}

void Test_FTCommunicationVerify_WifiTest::rxHandler(void *instance, const FT_Prot_V2_Packet& packet)
{
    Test_FTCommunicationVerify_WifiTest* device = static_cast<Test_FTCommunicationVerify_WifiTest*>(instance);
    device->RxPackets.append(packet);
}

Test_FTCommunicationVerify_WifiTest::VCUtestResponse Test_FTCommunicationVerify_WifiTest::readResponse(FT_Prot_V2_Requests *m_request)
{
    VCUtestResponse _VCUtestResponse;

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            _VCUtestResponse.result = m_request->Response.Payload[0];
        }
    }
    return _VCUtestResponse;
}

Test_FTCommunicationVerify_WifiTest::IPResponse Test_FTCommunicationVerify_WifiTest::readIP(FT_Prot_V2_Requests *m_request)
{
    IPResponse _IPResponse;
    int _ipv4Offset = 0;
    int _ipv6Offset = 4;           

    if (!m_request->haveError)
    {
        if (m_ID.FromStream(m_request->Response.Payload))
        {
            _IPResponse.IPv4.fromStdString(DataConverters::ArrayToString(m_request->Response.Payload, _ipv4Offset)); /*= DataConverters::ArrayToString(m_request->Response.Payload, _ipv4Offset);*/
            _IPResponse.IPv6.fromStdString(DataConverters::ArrayToString(m_request->Response.Payload, _ipv6Offset));
        }
    }
    return _IPResponse;
}

bool Test_FTCommunicationVerify_WifiTest::pingIpAddress(QString ipAddress)
{
    QProcess ping;

    QStringList arguments;

    arguments << "-n" << "4" << ipAddress;

    ping.start("ping", arguments);
    ping.waitForFinished();

    QString pingOutput = ping.readAll();

    QStringList pingOutputLines = pingOutput.split('\r', Qt::SkipEmptyParts);

    if(pingOutputLines.at(7).contains("Perdidos = 0"))
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Test_FTCommunicationVerify_WifiTest::slot_CancelButtonClicked()
{
    m_state = Test_FTCommunicationVerify_WifiTest::State::Canceled;
}
