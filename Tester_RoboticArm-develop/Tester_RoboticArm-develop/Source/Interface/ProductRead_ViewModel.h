#ifndef PRODUCTREAD_VIEWMODEL_H
#define PRODUCTREAD_VIEWMODEL_H

#include <QObject>
#include <QDebug>
#include <QColor>
#include <QTimer>

class ProductRead_ViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool     textInputEnabled            READ    getTextInputEnabled         WRITE   setTextInputEnabled         NOTIFY  textInputEnabledChanged)
    Q_PROPERTY(bool     textInputVisible            READ    textInputVisible            WRITE   setTextInputVisible         NOTIFY  textInputVisibleChanged)
    Q_PROPERTY(bool     buttonOkEnabled             READ    getButtonOkEnabled          WRITE   setButtonOkEnabled          NOTIFY  buttonOkEnabledChanged)
    Q_PROPERTY(bool     buttonOkVisible             READ    buttonOkVisible             WRITE   setButtonOkVisible          NOTIFY  buttonOkVisibleChanged)
    Q_PROPERTY(bool     rectangleInfoVisible        READ    getRectangleInfoVisible     WRITE   setRectangleInfoVisible     NOTIFY  rectangleInfoVisibleChanged)
    Q_PROPERTY(QColor   rectangleInfoColor          READ    getRectangleInfoColor       WRITE   setRectangleInfoColor       NOTIFY  rectangleInfoColorChanged)
    Q_PROPERTY(QColor   textInfoColor               READ    getTextInfoColor            WRITE   setTextInfoColor            NOTIFY  textInfoColorChanged)
    Q_PROPERTY(QColor   rectangleTextInputColor     READ    getRectangleTextInputColor  WRITE   setRectangleTextInputColor  NOTIFY  rectangleTextInputColorChanged)
    Q_PROPERTY(QString  qrCode                      READ    getQrCode                   WRITE   setQrCode                   NOTIFY  qrCodeChanged)
    Q_PROPERTY(QString  textInfo                    READ    getTextInfo                 WRITE   setTextInfo                 NOTIFY  textInfoChanged)

public:
    ProductRead_ViewModel();

    QString getQrCode() const;
    void setQrCode(QString newQrCode);

    bool getTextInputEnabled() const;
    void setTextInputEnabled(bool newBool);

    bool getButtonOkEnabled() const;
    void setButtonOkEnabled(bool newButtonOkEnabled);

    bool getRectangleInfoVisible() const;
    void setRectangleInfoVisible(bool newRectangleInfoVisible);

    QColor getRectangleInfoColor() const;
    void setRectangleInfoColor(const QColor &newRectangleInfoColor);

    QString getTextInfo() const;
    void setTextInfo(const QString &newTextInfo);

    QColor getTextInfoColor() const;
    void setTextInfoColor(const QColor &newTextInfoColor);

    QColor getRectangleTextInputColor() const;
    void setRectangleTextInputColor(const QColor &newRectangleTextInput);

    Q_INVOKABLE void okButtonClicked();

    Q_INVOKABLE void okCompleteTestButtonClicked();

    Q_INVOKABLE void refreshButtonClicked();

    void closeWindow();
    void closeRecInfo();

    bool textInputVisible() const;
    void setTextInputVisible(bool newTextInputVisible);

    bool buttonOkVisible() const;
    void setButtonOkVisible(bool newButtonOkVisible);

    void errorMessage(QString message);

signals:
    void qrCodeChanged();

    void textInputEnabledChanged();

    void buttonOkEnabledChanged();

    void rectangleTextInputColorChanged();

    void rectangleInfoColorChanged();

    void textInfoChanged();

    void textInfoColorChanged();

    void rectangleInfoVisibleChanged();

    void closeWindowSignal();

    void userIsLogged(bool loginStatus);
    void sendQrCodeToBackEnd(QString qrCode);
    void sendSetColorIconFT700();
    void sendSetFT700TextCOM(QString COMDoorFT);
    void onOkCompleteTestButtonClicked();

    void textInputVisibleChanged();

    void buttonOkVisibleChanged();

    void resetTestAfterError();

    void sendMessageToTextBox(QString message);

    // void setStartButtonVisible(bool visible);

private:
    QString m_qrCode;
    bool m_textInputEnabled;
    bool m_buttonOkEnabled;
    QColor m_rectangleTextInput;
    QColor m_rectangleInfoColor;
    QString m_textInfo;
    QColor m_textInfoColor;
    bool m_rectangleInfoVisible;
    QTimer m_closeWindowTimer;
    QTimer m_closeRecInfoTimer;
    bool m_textInputVisible;
    bool m_buttonOkVisible;
};

#endif // PRODUCTREAD_VIEWMODEL_H
