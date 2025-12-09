#include "TestResult_ItemError_ViewModel.h"

TestResult_ItemError_ViewModel::TestResult_ItemError_ViewModel(QObject *parent)
    : QObject{parent}
{

}

QString TestResult_ItemError_ViewModel::channel() const
{
    return m_channel;
}

void TestResult_ItemError_ViewModel::setChannel(const QString &newChannel)
{
    if (m_channel == newChannel)
        return;
    m_channel = newChannel;
    emit channelChanged();
}

ObjectListModel *TestResult_ItemError_ViewModel::RepairSuggestion()
{
    return &m_RepairSuggestion;
}

QString TestResult_ItemError_ViewModel::errorDescriptionGet() const
{
    return m_errorDescription;
}

void TestResult_ItemError_ViewModel::errorDescriptionSet(const QString &newErrorDescription)
{
    if (m_errorDescription == newErrorDescription)
        return;
    m_errorDescription = newErrorDescription;
    emit errorDescriptionChanged();
}
