#include "Dummy_Process.h"
#include <QDateTime>

Dummy_Process::Dummy_Process(int timeoutMs, bool undefined) :
    Process_Base(tr("Contador de ") + QString::number(timeoutMs) + "ms"),
    m_timeoutMs(timeoutMs),
    m_undefined(undefined)
{
    Reset_Local();
}

void Dummy_Process::Reset_Local()
{
    m_stampMs = QDateTime::currentMSecsSinceEpoch();
    m_lastProg = 0;
    m_finished = false;
}

void Dummy_Process::Reset()
{
    Reset_Local();
}

int Dummy_Process::Progress()
{
    qint64 _actual = QDateTime::currentMSecsSinceEpoch();
    int _diff = _actual - m_stampMs;
    int _progress = (_diff * 100) / m_timeoutMs;
    if (_progress > 100)
    {
        _progress = 100;
    }
    return _progress;
}

bool Dummy_Process::Undefined()
{
    return m_undefined;
}

bool Dummy_Process::Exec()
{
    int _newProg = Progress();
    if (_newProg >= 100)
    {
        m_finished = true;
        emit OnFinished();
    }
    if (!m_undefined)
    {
        if (_newProg > m_lastProg)
        {
            emit OnProgressChanged();
            m_lastProg = _newProg;
        }
    }
    return m_finished;
}
