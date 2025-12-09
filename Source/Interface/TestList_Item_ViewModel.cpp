#include "TestList_Item_ViewModel.h"

TestList_Item_ViewModel::TestList_Item_ViewModel(Test_Base* test, QObject *parent)
    : QObject{parent},
    m_test(test),
    m_selected(false)
{
    loadFromBase(m_test);
}

TestList_Item_ViewModel::~TestList_Item_ViewModel()
{
    m_testList.ClearAndDelete();
}

QString TestList_Item_ViewModel::name()
{
    return m_name;
}

void TestList_Item_ViewModel::setName(const QString &value)
{
    if(m_name != value)
    {
        m_name = value;
        emit nameChanged();
    }
}

void TestList_Item_ViewModel::loadFromBase(Test_Base *test)
{
    if (test == nullptr)
    {
        return;
    }
    setName(test->name);
}

bool TestList_Item_ViewModel::selectedGet() const
{
    return m_selected;
}

void TestList_Item_ViewModel::selectedSet(bool newSelected)
{
    if (m_selected == newSelected)
        return;
    m_selected = newSelected;
    m_test->selected = newSelected;
    emit selectedChanged();
}

