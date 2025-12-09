#include "TestList_ViewModel.h"

TestList_ViewModel::TestList_ViewModel(Devices_Controller *controller, QObject *parent)
    : QObject{parent},
    m_controller(controller)
{
    connect(controller, &Devices_Controller::testListReady, this, &TestList_ViewModel::testListReadyHandler);
}

TestList_ViewModel::~TestList_ViewModel()
{
    m_groupList.ClearAndDelete();
}

ObjectListModel *TestList_ViewModel::Groups()
{
    return &m_groupList;
}

void TestList_ViewModel::testListReadyHandler(QVector<Test_Base *>& testsList)
{
    loadFromList(testsList);
}

TestList_Group_ViewModel* TestList_ViewModel::findGroup(Test_Base* test)
{
    for (int _count = 0; _count < m_groupList.count(); _count++)
    {
        TestList_Group_ViewModel* _groupVM = static_cast<TestList_Group_ViewModel*>(m_groupList.get(_count));
        if (_groupVM->groupName() == test->groupName)
        {
            return _groupVM;
        }
    }
    return nullptr;
}

void TestList_ViewModel::loadFromList(QVector<Test_Base *>& testsList)
{
    foreach(Test_Base* test, testsList)
    {
        TestList_Group_ViewModel* _groupVM = findGroup(test);
        if (_groupVM == nullptr)
        {
            _groupVM = new TestList_Group_ViewModel(test, this);
            m_groupList.append(_groupVM);
        }
        TestList_Item_ViewModel* _itemVM = _groupVM->findItem(test);
        if (_itemVM == nullptr)
        {
            _itemVM = new TestList_Item_ViewModel(test, this);
            _groupVM->Tests()->append(_itemVM);
        }
    }

    if(testsList.isEmpty())
    {
        m_groupList.clear();
    }
}
