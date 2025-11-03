#ifndef TESTLIST_ITEM_VIEWMODEL_H
#define TESTLIST_ITEM_VIEWMODEL_H

#include "ITest.h"
#include <ObjectListModel.h>
#include <QObject>

class TestList_Item_ViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(bool selected READ selectedGet WRITE selectedSet NOTIFY selectedChanged)

public:
    TestList_Item_ViewModel(Test_Base* test, QObject *parent = nullptr);
    ~TestList_Item_ViewModel();

    QString name();
    void setName(const QString &value);

    bool selectedGet() const;
    void selectedSet(bool newSelected);

    ObjectListModel* Tests();

signals:
    void nameChanged();

    void selectedChanged();

    void TestsChanged();

private:
    Test_Base* m_test;

    ObjectListModel m_testList;

    QString m_name;

    void loadFromBase(Test_Base* test);

    bool m_selected;

};

#endif // TESTLIST_ITEM_VIEWMODEL_H
