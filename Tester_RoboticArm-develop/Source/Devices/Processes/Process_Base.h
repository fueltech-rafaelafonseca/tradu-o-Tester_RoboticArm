#ifndef PROCESS_BASE_H
#define PROCESS_BASE_H

#include "ITask.h"

class Process_Base : public ITask
{
    Q_OBJECT
public:
    Process_Base(QString title);

    virtual bool Exec(void) = 0;
    virtual void Stop(void) {}
    virtual void Reset(void) {}

    // ITask
    int Progress() override;
    QString Title() override;
    bool Finished() override;
    bool Undefined() override;
    bool BlockInterface() override;
    bool HasError() override;
    QString Error() override;
    QString Solution() override;

protected:
    QString m_title;
    bool m_finished;
    bool m_hasError;
};

#endif // PROCESS_BASE_H
