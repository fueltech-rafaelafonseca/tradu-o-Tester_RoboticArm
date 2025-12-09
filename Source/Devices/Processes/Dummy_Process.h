#ifndef DUMMY_PROCESS_H
#define DUMMY_PROCESS_H

#include "Process_Base.h"

class Dummy_Process: public Process_Base
{
    Q_OBJECT
public:
    explicit Dummy_Process(int timeoutMs, bool undefined = false);

    bool Exec(void) override;
    void Reset(void) override;

    // ITask
    int Progress() override;
    bool Undefined() override;

private:
    void Reset_Local(void);
    int m_timeoutMs;
    qint64 m_stampMs;
    int m_lastProg;
    bool m_undefined;
};

#endif // DUMMY_PROCESS_H
