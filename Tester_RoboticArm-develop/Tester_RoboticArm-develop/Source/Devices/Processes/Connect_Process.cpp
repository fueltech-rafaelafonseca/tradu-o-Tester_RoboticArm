#include "Connect_Process.h"

Connect_Process::Connect_Process(Device_Info& info, QTcpSocket* connection) :
    Process_Base(tr("Conectando ao device ") + info.deviceName() + " SN:" + info.SerialNumber),
    m_deviceInfo(info),
    m_tcpClient(connection)
{
    Reset_Local();
}


void Connect_Process::Reset_Local()
{
    m_state = Connect_Process::Init;
}

void Connect_Process::Reset()
{
    Reset_Local();
}

bool Connect_Process::Undefined()
{
    return true;
}

bool Connect_Process::BlockInterface()
{
    return true;
}

QTcpSocket *Connect_Process::Connection()
{
    return m_tcpClient;
}

bool Connect_Process::Exec()
{
    switch (m_state)
    {
        case Connect_Process::Init:
        {
            if (m_tcpClient != nullptr)
            {
                m_tcpClient->connectToHost(m_deviceInfo.ip, m_deviceInfo.port);
                m_state = Connect_Process::Wait;
            }
            else
            {
                m_finished = true;
                m_hasError = true;
                emit OnFinished();
            }
        }
        break;

        case Connect_Process::Wait:
        {
            if (m_tcpClient->state() == QTcpSocket::ConnectedState)
            {
                m_finished = true;
                emit OnFinished();
            }
        }
        break;
    }
    return m_finished;
}
