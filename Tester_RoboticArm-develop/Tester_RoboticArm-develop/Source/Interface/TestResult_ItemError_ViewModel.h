#ifndef TESTRESULT_ITEMERROR_VIEWMODEL_H
#define TESTRESULT_ITEMERROR_VIEWMODEL_H

#include <QObject>
#include <ObjectListModel.h>

class TestResult_ItemError_ViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString channel READ channel WRITE setChannel NOTIFY channelChanged)
    Q_PROPERTY(ObjectListModel* RepairSuggestion READ RepairSuggestion NOTIFY RepairSuggestionChanged)
    Q_PROPERTY(QString errorDescription READ errorDescriptionGet WRITE errorDescriptionSet NOTIFY errorDescriptionChanged)
public:
    explicit TestResult_ItemError_ViewModel(QObject *parent = nullptr);

    QString channel() const;
    void setChannel(const QString &newChannel);

    ObjectListModel *RepairSuggestion();

    QString errorDescriptionGet() const;
    void errorDescriptionSet(const QString &newErrorDescription);

signals:

    void channelChanged();
    void RepairSuggestionChanged();

    void errorDescriptionChanged();

private:
    QString m_channel;
    ObjectListModel m_RepairSuggestion;
    QString m_errorDescription;
};

#endif // TESTRESULT_ITEMERROR_VIEWMODEL_H
