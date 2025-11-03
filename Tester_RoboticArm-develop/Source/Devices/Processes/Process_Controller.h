#ifndef PROCESS_CONTROLLER_H
#define PROCESS_CONTROLLER_H

#include "Tasks_Controller.h"
#include "Process_Base.h"

class Process_Controller
{
public:
    explicit Process_Controller(Tasks_Controller* tasksCtrl = nullptr);

    void Timming_Proc(void);
    bool Process_Add(Process_Base* process);

private:
    Tasks_Controller* m_tasksCtrl;
    QVector<Process_Base*> m_processes;
};

#endif // DEVICES_TASKMANAGER_H
