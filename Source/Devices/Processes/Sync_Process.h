#ifndef SYNC_PROCESS_H
#define SYNC_PROCESS_H

//#include "Adjusts/Adjust.h"
#include "Process_Base.h"
#include "FT_Prot_V2/FT_Prot_V2_Comm.h"

class Sync_Process: public Process_Base
{
    Q_OBJECT
public:
//    explicit Sync_Process(FT_Prot_V2_Comm::FT_Prot_V2_DevData* data, Adjust* adjust, FT_Prot_V2_Comm* protocol);
    explicit Sync_Process(FT_Prot_V2_Comm::FT_Prot_V2_DevData* data, FT_Prot_V2_Comm* protocol);

    bool Exec(void) override;
    void Reset(void) override;

    // ITask
    int Progress() override;

private:
    enum
    {
        Init,
        Transmit,
        Finish
    } m_state;

    void Reset_Local(void);

    FT_Prot_V2_Requests m_request;
    FT_Prot_V2_Comm* m_protocol;
//    Adjust* m_adjust;
    int m_actualID;
    FT_Prot_V2_Comm::FT_Prot_V2_DevData m_data;
};

#endif // SYNC_PROCESS_H
