#include "Process_Controller.h"

Process_Controller::Process_Controller(Tasks_Controller* tasksCtrl) :
    m_tasksCtrl(tasksCtrl),
    m_processes()
{

}

void Process_Controller::Timming_Proc()
{
    for(int _procIdx = 0; _procIdx < (int)m_processes.size(); _procIdx++)
    {
        Process_Base* _proc = m_processes[_procIdx];
        if (_proc->Exec())
        {
            m_processes.erase(m_processes.begin() + _procIdx);
            if (m_tasksCtrl != nullptr)
            {
                m_tasksCtrl->Task_Remove(_proc);
            }
            delete _proc;
        }
    }
}

bool Process_Controller::Process_Add(Process_Base *process)
{
    m_processes.push_back(process);
    if (m_tasksCtrl != nullptr)
    {
        m_tasksCtrl->Task_Add(process);
    }
    return true;
}
