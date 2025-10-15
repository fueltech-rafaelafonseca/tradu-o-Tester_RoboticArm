#include "Process_Base.h"

Process_Base::Process_Base(QString title) :
    ITask(nullptr),
    m_title(title),
    m_finished(false),
    m_hasError(false)
{

}

int Process_Base::Progress()
{
    return 0;
}

QString Process_Base::Title()
{
    return m_title;
}

bool Process_Base::Finished()
{
    return m_finished;
}

bool Process_Base::Undefined()
{
    return false;
}

bool Process_Base::BlockInterface()
{
    return false;
}

bool Process_Base::HasError()
{
    return m_hasError;
}

QString Process_Base::Error()
{
    return "";
}

QString Process_Base::Solution()
{
    return "";
}
