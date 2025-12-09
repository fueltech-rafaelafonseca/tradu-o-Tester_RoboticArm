#include "TestResult_RepairSuggestion_ViewModel.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>

TestResult_RepairSuggestion_ViewModel::TestResult_RepairSuggestion_ViewModel()
{

}

QString TestResult_RepairSuggestion_ViewModel::title() const
{
    return m_title;
}

void TestResult_RepairSuggestion_ViewModel::titleSet(const QString &newTitle)
{
    if (m_title == newTitle)
        return;
    m_title = newTitle;
    emit titleChanged();
}

QString TestResult_RepairSuggestion_ViewModel::description() const
{
    return m_description;
}

void TestResult_RepairSuggestion_ViewModel::descriptionSet(const QString &newDescription)
{
    if (m_description == newDescription)
        return;
    m_description = newDescription;
    emit descriptionChanged();

}
