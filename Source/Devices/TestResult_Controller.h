#ifndef TESTRESULT_CONTROLLER_H
#define TESTRESULT_CONTROLLER_H

#include <QObject>
#include <QTimer>
#include "TestResult.h"
#include "TestResult_Controller.h"
#include "Network/ApiService.h"
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>

class TestResult_Controller: public ApiService
{
    Q_OBJECT

public:
    TestResult_Controller();

    void sendResultToDatabase(TestResult* testResult);
    void saveResultInLocalStorage(QJsonObject testResultJson);
    void sendOldestJsonToDatabase();

signals:
    void apiOnline(bool online);
    void localFileExists(bool exists);

private:
    void run(void);

    bool checkApi();
    bool checkLocalFile();

    QTimer m_worker;
    bool m_isApiOnline;
    bool m_isLocalFileExists;
};

#endif // TESTRESULT_CONTROLLER_H
