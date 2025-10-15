#ifndef TESTLIST_GROUP_VIEWMODEL_H
#define TESTLIST_GROUP_VIEWMODEL_H

#include "ObjectListModel.h"
#include <QObject>
#include <TestList_Item_ViewModel.h>
#include "ITest.h"

class TestList_Group_ViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(ObjectListModel* Tests READ Tests NOTIFY TestsChanged)
    Q_PROPERTY(QString groupName READ groupName WRITE setGroupName NOTIFY groupNameChanged)
    Q_PROPERTY(bool selected READ selectedGet WRITE selectedSet NOTIFY selectedChanged)

public:
    explicit TestList_Group_ViewModel(Test_Base* test, QObject *parent = nullptr);
    ~TestList_Group_ViewModel();

    QString groupName();
    void setGroupName(const QString &value);

    bool selectedGet() const;
    void selectedSet(bool newSelected);

    ObjectListModel* Tests();

    TestList_Item_ViewModel* findItem(Test_Base* test);

signals:
    void selectedChanged();

    void groupNameChanged();

    void TestsChanged();

private:
    Test_Base* m_test;

    QString m_groupName;

    ObjectListModel m_testList;

    void loadFromBase(Test_Base* test);

    bool m_selected;
};

#endif // TESTLIST_GROUP_VIEWMODEL_H
