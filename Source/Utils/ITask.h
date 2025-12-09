#ifndef ITASK_H
#define ITASK_H

#include <QObject>

class ITask : public QObject
{
    Q_OBJECT
public:
    explicit ITask(QObject* parent = nullptr);   // <-- SOMENTE declaração

    virtual ~ITask() {}

    virtual int Progress() = 0;
    virtual QString Title() = 0;
    virtual bool Finished() = 0;
    virtual bool Undefined() = 0;
    virtual bool BlockInterface() = 0;
    virtual bool HasError() = 0;
    virtual QString Error() = 0;
    virtual QString Solution() = 0;

signals:
    void OnProgressChanged();
    void OnFinished();
};

#endif // ITASK_H
