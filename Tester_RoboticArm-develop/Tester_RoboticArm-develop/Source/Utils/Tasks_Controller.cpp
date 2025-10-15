#include "Tasks_Controller.h"

Tasks_Controller::Tasks_Controller(QObject* parent) :
    QObject(parent)

{

}

void Tasks_Controller::Task_Add(ITask *task)
{
    if (!m_tasks.contains(task))
    {
        m_tasks.append(task);
        emit Task_Added(task);
    }
}

void Tasks_Controller::Task_Remove(ITask *task)
{
    if (m_tasks.removeOne(task))
    {
        emit Task_Removed(task);
    }
}
