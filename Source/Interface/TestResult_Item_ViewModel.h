#ifndef TESTRESULT_ITEM_VIEWMODEL_H
#define TESTRESULT_ITEM_VIEWMODEL_H

#include "ITest.h"
#include <ObjectListModel.h>
#include <QObject>
#include <QColor>

class TestResult_Item_ViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(ObjectListModel* ItemError READ ItemError NOTIFY ItemErrorChanged)
    Q_PROPERTY(ObjectListModel* ItemRepair READ ItemRepair NOTIFY ItemRepairChanged)
    Q_PROPERTY(QString name READ name WRITE nameSet NOTIFY nameChanged)
    Q_PROPERTY(Test_Base::TestStateEnum testState READ testStateGet WRITE testStateSet NOTIFY testStateChanged)
    Q_PROPERTY(QUrl icon READ iconGet WRITE setIcon NOTIFY iconChanged)
    Q_PROPERTY(QColor color READ colorGet WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(int iconWidth READ iconWidthGet WRITE setIconWidth NOTIFY iconWidthChange)
    Q_PROPERTY(bool checked READ getChecked WRITE setChecked NOTIFY checkedChanged)

public:
    TestResult_Item_ViewModel(Test_Base* test);
    ~TestResult_Item_ViewModel();

    QString name();
    void nameSet(const QString &value);

    Test_Base::TestStateEnum testStateGet() const;
    void testStateSet(Test_Base::TestStateEnum newTestState);


    QUrl iconGet();
    void setIcon(QUrl &value);

    QColor colorGet();
    void setColor(QColor &value);

    int iconWidthGet();
    void setIconWidth(int value);

    void changeIcon();

    bool getChecked() const;
    void setChecked(bool newChecked);

    ObjectListModel *ItemError();

    ObjectListModel *ItemRepair();

signals:
    void nameChanged();

    void testStateChanged();

    void errorDescriptionChanged();

    void iconChanged();

    void colorChanged();

    void iconWidthChange();

    void checkedChanged();

    void ItemErrorChanged();

    void ItemRepairChanged();

private:
    Test_Base* m_test;

    ObjectListModel m_testList;

    QString m_name;

    QString m_errorDescripiton;

    QUrl m_icon;

    QColor m_color;

    int m_iconWidth;

    void loadFromBase(Test_Base* test);

    Test_Base::TestStateEnum m_testState;

    bool m_checked;

    ObjectListModel m_ItemError;

    ObjectListModel m_ItemRepair;
};

#endif // TESTRESULT_ITEM_VIEWMODEL_H
