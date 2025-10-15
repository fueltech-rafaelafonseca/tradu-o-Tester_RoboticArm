#ifndef LOGIN_VIEWMODEL_H
#define LOGIN_VIEWMODEL_H

#include <QObject>
#include <QDebug>
#include <QColor>

class Login_ViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString password READ getPassword WRITE setPassword NOTIFY passwordChanged)
    Q_PROPERTY(bool textInputEnabled READ getTextInputEnabled WRITE setTextInputEnabled NOTIFY textInputEnabledChanged)
    Q_PROPERTY(bool buttonOkEnabled READ getButtonOkEnabled WRITE setButtonOkEnabled NOTIFY buttonOkEnabledChanged)
    Q_PROPERTY(bool rectangleInfoVisible READ getRectangleInfoVisible WRITE setRectangleInfoVisible NOTIFY rectangleInfoVisibleChanged)
    Q_PROPERTY(QColor rectangleInfoColor READ getRectangleInfoColor WRITE setRectangleInfoColor NOTIFY rectangleInfoColorChanged)
    Q_PROPERTY(QString textInfo READ getTextInfo WRITE setTextInfo NOTIFY textInfoChanged)
    Q_PROPERTY(QColor textInfoColor READ getTextInfoColor WRITE setTextInfoColor NOTIFY textInfoColorChanged)
    Q_PROPERTY(QColor rectangleTextInputColor READ getRectangleTextInputColor WRITE setRectangleTextInputColor NOTIFY rectangleTextInputColorChanged)
public:
    Login_ViewModel();

    QString getPassword() const;
    void setPassword(QString newPassword);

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

    Q_INVOKABLE void refreshButtonClicked();

signals:
    void passwordChanged();

    void textInputEnabledChanged();

    void buttonOkEnabledChanged();

    void rectangleTextInputColorChanged();

    void rectangleInfoColorChanged();

    void textInfoChanged();

    void textInfoColorChanged();

    void rectangleInfoVisibleChanged();

    void userIsLogged(bool loginStatus);

private:
    QString m_password;
    bool m_textInputEnabled;
    bool m_buttonOkEnabled;
    QColor m_rectangleTextInput;
    QColor m_rectangleInfoColor;
    QString m_textInfo;
    QColor m_textInfoColor;
    bool m_rectangleInfoVisible;
};

#endif // LOGIN_VIEWMODEL_H
