#ifndef TESTLIST_VIEWMODEL_H
#define TESTLIST_VIEWMODEL_H

#include <Devices_Controller.h>
#include <QObject>
#include <TestList_Group_ViewModel.h>
#include <TestList_Item_ViewModel.h>
#include "ITest.h"
#include "ObjectListModel.h"


class TestList_ViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(ObjectListModel* Groups READ Groups NOTIFY GroupsChanged)

public:
    explicit TestList_ViewModel(Devices_Controller *controller, QObject *parent = nullptr);

    ~TestList_ViewModel();

    ObjectListModel* Groups();

signals:
    void GroupsChanged();
    void TestsChanged();

private:
    void testListReadyHandler(QVector<Test_Base*>& testsList);
    TestList_Group_ViewModel* findGroup(Test_Base* test);

    ObjectListModel m_groupList;

    void loadFromList(QVector<Test_Base*>&);

    Devices_Controller *m_controller;

};

#endif // TESTLIST_VIEWMODEL_H
