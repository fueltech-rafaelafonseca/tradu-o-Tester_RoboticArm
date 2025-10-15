#ifndef TESTRESULT_VIEWMODEL_H
#define TESTRESULT_VIEWMODEL_H

#include <QObject>
#include <Devices_Controller.h>
#include "ITest.h"
#include "ObjectListModel.h"
#include "TestResult_Group_ViewModel.h"
#include "TestResult_Item_ViewModel.h"
#include "TestResult_ItemError_ViewModel.h"
#include "TestResult_RepairSuggestion_ViewModel.h"

class TestResult_ViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(ObjectListModel* Groups READ Groups NOTIFY GroupsChanged)
public:
    TestResult_ViewModel(Devices_Controller *controller);

    ~TestResult_ViewModel();

    ObjectListModel* Groups();

    QJsonObject loadJson(QString filename);

    //Q_INVOKABLE void repairSuggestion();
    void repairSuggestion(QString groupName, QJsonObject &jsonRepair);
    QJsonObject findErrorsByName(QJsonObject jsonObject, QString name);

    QJsonObject displayChannelErrors(QJsonObject errorsObject, QString comparisonString);
    int extrairNumero(const QString& str);
signals:
    void GroupsChanged();
    void TestsChanged();

private:
    void testResultHandler(QVector<Test_Base*>& testResult);
    TestResult_Group_ViewModel* findGroup(Test_Base* test);

    void testStateUpdate(Test_Base::TestStateEnum testState, QString groupName, QString name);

    void channelListUpdate(QString channel, QString groupName, QString name, QString errorDescription);

    void groupStateReset();

    ObjectListModel m_groupList;

    void loadFromList(QVector<Test_Base*>& testResult);

    Devices_Controller *m_controller;
};

#endif // TESTRESULT_VIEWMODEL_H
