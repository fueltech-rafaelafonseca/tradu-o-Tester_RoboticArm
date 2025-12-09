#ifndef TASKS_CONTROLLER_H
#define TASKS_CONTROLLER_H

#include "ITask.h"
#include <QObject>

class Tasks_Controller : public QObject
{
    Q_OBJECT
public:
    explicit Tasks_Controller(QObject* parent = nullptr);

    void Task_Add(ITask* task);
    void Task_Remove(ITask* task);

signals:
    void Task_Added(ITask* task);
    void Task_Removed(ITask* task);

private:
    QVector<ITask*> m_tasks;
};

#endif // TASKS_CONTROLLER_H
