#include "TestResult_Item_ViewModel.h"

TestResult_Item_ViewModel::TestResult_Item_ViewModel(Test_Base *test) :
    m_test(test),
    m_testState(test->testState)
{
    loadFromBase(m_test);
    changeIcon();
    m_checked = false;
}

TestResult_Item_ViewModel::~TestResult_Item_ViewModel()
{
    m_testList.ClearAndDelete();
}

QString TestResult_Item_ViewModel::name()
{
    return m_name;
}

void TestResult_Item_ViewModel::nameSet(const QString &value)
{
    if(m_name != value)
    {
        m_name = value;
        emit nameChanged();
    }
}

Test_Base::TestStateEnum TestResult_Item_ViewModel::testStateGet() const
{
    return m_testState;
}

void TestResult_Item_ViewModel::testStateSet(Test_Base::TestStateEnum newTestState)
{
    if(m_testState == newTestState)
        return;
    m_testState = newTestState;
    changeIcon();
    emit testStateChanged();
}


QUrl TestResult_Item_ViewModel::iconGet()
{
    return m_icon;
}

void TestResult_Item_ViewModel::setIcon(QUrl &value)
{
    if (m_icon != value)
    {
        m_icon = value;
        emit iconChanged();
    }
}

QColor TestResult_Item_ViewModel::colorGet()
{
    return m_color;
}

void TestResult_Item_ViewModel::setColor(QColor &value)
{
    if(m_color != value)
    {
        m_color = value;
        emit colorChanged();
    }
}

int TestResult_Item_ViewModel::iconWidthGet()
{
    return m_iconWidth;
}

void TestResult_Item_ViewModel::setIconWidth(int value)
{
    if(m_iconWidth != value)
    {
        m_iconWidth = value;
        emit iconWidthChange();
    }
}

void TestResult_Item_ViewModel::loadFromBase(Test_Base *test)
{
    if(test == nullptr)
        return;
    nameSet(test->name);
}

void TestResult_Item_ViewModel::changeIcon()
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


bool TestResult_Item_ViewModel::getChecked() const
{
    return m_checked;
}

void TestResult_Item_ViewModel::setChecked(bool newChecked)
{
    if (m_checked == newChecked)
        return;
    m_checked = newChecked;
    emit checkedChanged();
}

ObjectListModel *TestResult_Item_ViewModel::ItemError()
{
    return &m_ItemError;
}

ObjectListModel *TestResult_Item_ViewModel::ItemRepair()
{
    return &m_ItemRepair;
}
