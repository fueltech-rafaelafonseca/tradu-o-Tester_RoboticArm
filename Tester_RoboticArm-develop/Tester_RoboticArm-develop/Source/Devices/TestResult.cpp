#include "TestResult.h"

TestResult::TestResult()
{

}

QJsonObject TestResult::toJson()
{
    QJsonObject jsonObj;
    jsonObj["lote"] = lote;
    jsonObj["serie"] = serie;
    jsonObj["testerId"] = testerId;
    jsonObj["group"] = group;
    jsonObj["name"] = name;

    QJsonArray resultByChannelArray;
    for (const TestStateEnum &state : resultByChannel) {
        resultByChannelArray.append(QString::number(static_cast<int>(state)));
    }
    jsonObj["resultByChannelArray"] = resultByChannelArray;

    jsonObj["result"] = QString::number(static_cast<int>(result));

    QJsonArray descriptionArray;
    for (const QString &desc : description) {
        descriptionArray.append(desc);
    }
    jsonObj["descriptionArray"] = descriptionArray;

    return jsonObj;
}
