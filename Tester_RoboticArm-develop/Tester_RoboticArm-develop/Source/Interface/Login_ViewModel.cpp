#include "Login_ViewModel.h"

Login_ViewModel::Login_ViewModel()
{
    m_password = "";
    m_textInputEnabled = true;
    m_buttonOkEnabled = true;
    m_rectangleInfoVisible = false;
    m_rectangleTextInput = "white";
    m_textInfoColor = "white";
}

QString Login_ViewModel::getPassword() const
{
    return m_password;
}

void Login_ViewModel::setPassword(QString newPassword)
{
    if(m_password == newPassword)
        return;
    m_password = newPassword;
    emit passwordChanged();
}

bool Login_ViewModel::getTextInputEnabled() const
{
    return m_textInputEnabled;
}

void Login_ViewModel::setTextInputEnabled(bool newTextInputEnabled)
{
    if (m_textInputEnabled == newTextInputEnabled)
        return;
    m_textInputEnabled = newTextInputEnabled;
    emit textInputEnabledChanged();
}
bool Login_ViewModel::getButtonOkEnabled() const
{
    return m_buttonOkEnabled;
}

void Login_ViewModel::setButtonOkEnabled(bool newButtonOkEnabled)
{
    if (m_buttonOkEnabled == newButtonOkEnabled)
        return;
    m_buttonOkEnabled = newButtonOkEnabled;
    emit buttonOkEnabledChanged();
}

QColor Login_ViewModel::getRectangleTextInputColor() const
{
    return m_rectangleTextInput;
}

void Login_ViewModel::setRectangleTextInputColor(const QColor &newRectangleTextInput)
{
    if (m_rectangleTextInput == newRectangleTextInput)
        return;
    m_rectangleTextInput = newRectangleTextInput;
    emit rectangleTextInputColorChanged();
}

QColor Login_ViewModel::getRectangleInfoColor() const
{
    return m_rectangleInfoColor;
}

void Login_ViewModel::setRectangleInfoColor(const QColor &newRectangleInfoColor)
{
    if (m_rectangleInfoColor == newRectangleInfoColor)
        return;
    m_rectangleInfoColor = newRectangleInfoColor;
    emit rectangleInfoColorChanged();
}

QString Login_ViewModel::getTextInfo() const
{
    return m_textInfo;
}

void Login_ViewModel::setTextInfo(const QString &newTextInfo)
{
    if (m_textInfo == newTextInfo)
        return;
    m_textInfo = newTextInfo;
    emit textInfoChanged();
}

QColor Login_ViewModel::getTextInfoColor() const
{
    return m_textInfoColor;
}

void Login_ViewModel::setTextInfoColor(const QColor &newTextInfoColor)
{
    if (m_textInfoColor == newTextInfoColor)
        return;
    m_textInfoColor = newTextInfoColor;
    emit textInfoColorChanged();
}

bool Login_ViewModel::getRectangleInfoVisible() const
{
    return m_rectangleInfoVisible;
}

void Login_ViewModel::setRectangleInfoVisible(bool newRectangleInfoVisible)
{
    if (m_rectangleInfoVisible == newRectangleInfoVisible)
        return;
    m_rectangleInfoVisible = newRectangleInfoVisible;
    emit rectangleInfoVisibleChanged();
}

void Login_ViewModel::okButtonClicked()
{
    setTextInputEnabled(false);
    setButtonOkEnabled(false);
    if(m_password == "picoblau")
    {
        setRectangleInfoVisible(false);
        // setRectangleInfoColor("#22bc2f");
        // setTextInfo("Código Válido");
        // setTextInfoColor("black");
        // setRectangleTextInputColor("#22bc2f");
        emit userIsLogged(true);
    }
    else
    {
        if(m_password == "")
        {
            setRectangleInfoVisible(true);
            setRectangleInfoColor("#ce1a23");
            setTextInfo("Insira um Código");
            setTextInfoColor("white");
            setRectangleTextInputColor("#ce1a23");
        }
        else
        {
            setRectangleInfoVisible(true);
            setRectangleInfoColor("#ce1a23");
            setTextInfo("Código Inválido");
            setTextInfoColor("white");
            setRectangleTextInputColor("#ce1a23");
        }
    }
}

void Login_ViewModel::refreshButtonClicked()
{
    setTextInputEnabled(true);
    setRectangleInfoVisible(false);
    setRectangleTextInputColor("white");
    setTextInfoColor("black");
    setTextInfo("");
    setPassword("");
    setButtonOkEnabled(true);
}
