#ifndef TESTRESULT_GROUP_VIEWMODEL_H
#define TESTRESULT_GROUP_VIEWMODEL_H

#include "ObjectListModel.h"
#include <QObject>
#include "ITest.h"
#include "TestResult_Item_ViewModel.h"
#include <QColor>

class TestResult_Group_ViewModel : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(TestResultGroup)

    Q_PROPERTY(ObjectListModel* Tests READ Tests NOTIFY TestsChanged)
    Q_PROPERTY(QString groupName READ groupName WRITE setGroupName NOTIFY groupNameChanged)
    Q_PROPERTY(Test_Base::TestStateEnum testState READ testState WRITE setTestState NOTIFY testStateChanged)
    Q_PROPERTY(QUrl icon READ iconGet WRITE setIcon NOTIFY iconChanged)
    Q_PROPERTY(QColor color READ colorGet WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(int iconWidth READ iconWidthGet WRITE setIconWidth NOTIFY iconWidthChange)
public:
    TestResult_Group_ViewModel(Test_Base* test);
    ~TestResult_Group_ViewModel();

    QString groupName();
    void setGroupName(const QString &value);

    Test_Base::TestStateEnum testState();
    void setTestState(Test_Base::TestStateEnum newTestState);

    QUrl iconGet();
    void setIcon(QUrl &value);

    QColor colorGet();
    void setColor(QColor &value);

    int iconWidthGet();
    void setIconWidth(int value);

    void verifyTestState();

    void changeIcon();

    ObjectListModel* Tests();

    TestResult_Item_ViewModel* findItem(Test_Base* test);

signals:
    void TestsChanged();

    void groupNameChanged();

    void testStateChanged();

    void iconChanged();

    void colorChanged();

    void iconWidthChange();

private:
    Test_Base* m_test;

    ObjectListModel m_testList;

    QString m_groupName;

    QUrl m_icon;

    QColor m_color;

    int m_iconWidth;

    bool m_allTestsPass;

    bool m_anyNotTested;

    Test_Base::TestStateEnum m_testState;

    void loadFromBase(Test_Base* test);        
};

#endif // TESTRESULT_GROUP_VIEWMODEL_H
