#ifndef CONNECT_PROCESS_H
#define CONNECT_PROCESS_H

#include "Process_Base.h"
#include "Device_Info.h"

class Connect_Process: public Process_Base
{
    Q_OBJECT
public:
    explicit Connect_Process(Device_Info& info, QTcpSocket* connection);

    bool Exec(void) override;
    void Reset(void) override;

    // ITask
    bool Undefined() override;
    bool BlockInterface() override;

    QTcpSocket* Connection(void);

private:

    enum
    {
        Init,
        Wait,
    } m_state;

    void Reset_Local(void);
    Device_Info m_deviceInfo;
    QTcpSocket* m_tcpClient;

};

#endif // CONNECT_PROCESS_H
