#ifndef FT_PROT_V2_REQUESTS_H
#define FT_PROT_V2_REQUESTS_H

#include <cstdint>
#include <QByteArray>
#include <QIODevice>
#include <QDateTime>
#include "FT_Prot_V2_Packet.h"

class FT_Prot_V2_Requests
{
public:
    FT_Prot_V2_Requests();

    int Retries;
    int RetryNr;
    qint64 TimeStamp;
    int Timeout;

    bool isFinished;
    bool haveError;
    FT_Prot_V2_Packet Command;
    FT_Prot_V2_Packet Response;

    void Reset();

    enum
    {
        Transmiting,
        WaitResponse,
        ProcResponse,
        Finished
    } State;

private:
};

#endif // FT_PROT_V2_REQUESTS_H
