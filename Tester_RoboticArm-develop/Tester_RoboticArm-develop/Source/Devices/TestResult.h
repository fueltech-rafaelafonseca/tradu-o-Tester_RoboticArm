#ifndef TESTRESULT_H
#define TESTRESULT_H

#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

class TestResult : public QObject
{
    Q_OBJECT
public:
    TestResult();

    QJsonObject toJson();

    enum TestStateEnum
    {
        NotTested,
        Pass,
        Fail,
    };

    QString lote;
    QString serie;
    QString testerId;
    QString group;
    QString name;
    QVector<TestStateEnum> resultByChannel;
    TestStateEnum result;
    QVector<QString> description;
};

#endif // TESTRESULT_H
