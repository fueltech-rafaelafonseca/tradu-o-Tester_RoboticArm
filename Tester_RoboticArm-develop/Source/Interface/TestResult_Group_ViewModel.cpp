#include "TestResult_Group_ViewModel.h"

TestResult_Group_ViewModel::TestResult_Group_ViewModel(Test_Base *test) :
    m_test(test),
    m_testState(test->testState)
{
    loadFromBase(m_test);
    changeIcon();
    m_allTestsPass = true;
    m_anyNotTested = true;
}

TestResult_Group_ViewModel::~TestResult_Group_ViewModel()
{
    m_testList.ClearAndDelete();
}

QString TestResult_Group_ViewModel::groupName()
{
    return m_groupName;
}

void TestResult_Group_ViewModel::setGroupName(const QString &value)
{
    if (m_groupName != value)
    {
        m_groupName = value;
        emit groupNameChanged();
    }
}

Test_Base::TestStateEnum TestResult_Group_ViewModel::testState()
{
    return m_testState;
}

void TestResult_Group_ViewModel::setTestState(Test_Base::TestStateEnum newTestState)
{
    if(m_testState == newTestState)
        return;
    m_testState = newTestState;
    changeIcon();
    emit testStateChanged();
}

QUrl TestResult_Group_ViewModel::iconGet()
{
    return m_icon;
}

void TestResult_Group_ViewModel::setIcon(QUrl &value)
{
    if (m_icon != value)
    {
        m_icon = value;
        emit iconChanged();
    }
}

QColor TestResult_Group_ViewModel::colorGet()
{
    return m_color;
}

void TestResult_Group_ViewModel::setColor(QColor &value)
{
    if(m_color != value)
    {
        m_color = value;
        emit colorChanged();
    }
}

int TestResult_Group_ViewModel::iconWidthGet()
{
    return m_iconWidth;
}

void TestResult_Group_ViewModel::setIconWidth(int value)
{
    if(m_iconWidth != value)
    {
        m_iconWidth = value;
        emit iconWidthChange();
    }
}

ObjectListModel *TestResult_Group_ViewModel::Tests()
{
    return &m_testList;
}

TestResult_Item_ViewModel *TestResult_Group_ViewModel::findItem(Test_Base *test)
{
    for (int _count = 0; _count < m_testList.count(); _count++)
    {
        TestResult_Item_ViewModel* _itemVM = static_cast<TestResult_Item_ViewModel*>(m_testList.get(_count));
        if (_itemVM->name() == test->name)
        {
            return _itemVM;
        }
    }
    return nullptr;
}

void TestResult_Group_ViewModel::loadFromBase(Test_Base *test)
{
    if(test == nullptr)
        return;
    setGroupName(test->groupName);
}

void TestResult_Group_ViewModel::changeIcon()
{
    QUrl notTestedIcon("qrc:/Icones/notTested.svg");
    QUrl passIcon("qrc:/Icones/checkok.svg");
    QUrl failIcon("qrc:/Icones/notcheck.svg");

    QColor notTestedColor("#e9f030");
    QColor passColor("#22BC2F");
    QColor failColor("#CE1A23");

    switch(m_testState)
    {
        case Test_Base::TestStateEnum::NotTested:
        {
            setIcon(notTestedIcon);
            setColor(notTestedColor);
            setIconWidth(20);
        }
        break;

        case Test_Base::TestStateEnum::Pass:
        {
            setIcon(passIcon);
            setColor(passColor);
            setIconWidth(20);
        }
        break;

        case Test_Base::TestStateEnum::Fail:
        {
            setIcon(failIcon);
            setColor(failColor);
            setIconWidth(20);
        }
        break;
        }
}

void TestResult_Group_ViewModel::verifyTestState()
{
    m_allTestsPass = true;
    m_anyNotTested = true;

    for(int _count = 0; _count < m_testList.count(); _count++)
    {
        TestResult_Item_ViewModel* _itemVM = static_cast<TestResult_Item_ViewModel*>(m_testList.get(_count));

        if (_itemVM->testStateGet() == Test_Base::TestStateEnum::NotTested)
        {
            m_testState = Test_Base::TestStateEnum::NotTested;
            m_anyNotTested = true;
            break;
        }
        else if(_itemVM->testStateGet() == Test_Base::TestStateEnum::Fail)
        {
            m_allTestsPass = false;
            m_anyNotTested = false;
        }
        else
        {
            m_anyNotTested = false;
        }
    }

    if (m_allTestsPass && !m_anyNotTested)
    {
        m_testState = Test_Base::TestStateEnum::Pass;
    }
    else if(!m_anyNotTested)
    {
        m_testState = Test_Base::TestStateEnum::Fail;
    }
    changeIcon();
}
