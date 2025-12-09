#ifndef TESTRESULT_REPAIRSUGGESTION_VIEWMODEL_H
#define TESTRESULT_REPAIRSUGGESTION_VIEWMODEL_H

#include <QObject>

class TestResult_RepairSuggestion_ViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString title READ title WRITE titleSet NOTIFY titleChanged)
    Q_PROPERTY(QString description READ description WRITE descriptionSet NOTIFY descriptionChanged)

public:
    TestResult_RepairSuggestion_ViewModel();
    QString title() const;
    void titleSet(const QString &newTitle);
    QString description() const;
    void descriptionSet(const QString &newDescription);

signals:
    void titleChanged();
    void descriptionChanged();

private:
    QString m_title;
    QString m_description;
};

#endif // TESTRESULT_REPAIRSUGGESTION_VIEWMODEL_H
