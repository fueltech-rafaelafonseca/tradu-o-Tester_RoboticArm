#include "TestList_Group_ViewModel.h"

TestList_Group_ViewModel::TestList_Group_ViewModel(Test_Base* test, QObject *parent)
    : QObject{parent},
    m_test(test),
    m_selected(false)
{
    loadFromBase(m_test);
}

TestList_Group_ViewModel::~TestList_Group_ViewModel()
{
    m_testList.ClearAndDelete();
}

QString TestList_Group_ViewModel::groupName()
{
    return m_groupName;
}

void TestList_Group_ViewModel::setGroupName(const QString &value)
{
    if (m_groupName != value)
    {
        m_groupName = value;
        emit groupNameChanged();
    }
}

bool TestList_Group_ViewModel::selectedGet() const
{
    return m_selected;
}

void TestList_Group_ViewModel::selectedSet(bool newSelected)
{
    if (m_selected == newSelected)
        return;
    m_selected = newSelected;
    m_test->selected = newSelected;
    emit selectedChanged();

    foreach (QObject* _item, m_testList.Items())
    {
        TestList_Item_ViewModel* _itemVM = static_cast<TestList_Item_ViewModel*>(_item);
        _itemVM->selectedSet(newSelected);
    }
}

ObjectListModel *TestList_Group_ViewModel::Tests()
{
    return &m_testList;
}

TestList_Item_ViewModel *TestList_Group_ViewModel::findItem(Test_Base *test)
{
    for (int _count = 0; _count < m_testList.count(); _count++)
    {
        TestList_Item_ViewModel* _itemVM = static_cast<TestList_Item_ViewModel*>(m_testList.get(_count));
        if (_itemVM->name() == test->name)
        {
            return _itemVM;
        }
    }
    return nullptr;
}

void TestList_Group_ViewModel::loadFromBase(Test_Base *test)
{
    if (test == nullptr)
    {
        return;
    }
    setGroupName(test->groupName);
}
