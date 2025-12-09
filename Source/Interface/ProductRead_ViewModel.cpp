#include "ProductRead_ViewModel.h"

ProductRead_ViewModel::ProductRead_ViewModel()
{
    m_qrCode = ""; //1234567891FT70000000 || 1234567891FT700PLUS0
    m_textInputEnabled = false;
    m_buttonOkEnabled = false;
    m_textInputVisible = true;
    m_buttonOkVisible = true;
    m_rectangleInfoVisible = false;
    m_rectangleTextInput = "white";
    m_textInfoColor = "white";

    connect(&m_closeWindowTimer, &QTimer::timeout, this, &ProductRead_ViewModel::closeWindow);
    connect(&m_closeRecInfoTimer, &QTimer::timeout, this, &ProductRead_ViewModel::closeRecInfo);
}

QString ProductRead_ViewModel::getQrCode() const
{
    return m_qrCode;
}

void ProductRead_ViewModel::setQrCode(QString newQrCode)
{
    if(m_qrCode == newQrCode)
        return;
    m_qrCode = newQrCode;
    emit qrCodeChanged();
}

bool ProductRead_ViewModel::getTextInputEnabled() const
{
    return m_textInputEnabled;
}

void ProductRead_ViewModel::setTextInputEnabled(bool newTextInputEnabled)
{
    if (m_textInputEnabled == newTextInputEnabled)
        return;
    m_textInputEnabled = newTextInputEnabled;
    emit textInputEnabledChanged();
}
bool ProductRead_ViewModel::getButtonOkEnabled() const
{
    return m_buttonOkEnabled;
}

void ProductRead_ViewModel::setButtonOkEnabled(bool newButtonOkEnabled)
{
    if (m_buttonOkEnabled == newButtonOkEnabled)
        return;
    m_buttonOkEnabled = newButtonOkEnabled;
    emit buttonOkEnabledChanged();
}

QColor ProductRead_ViewModel::getRectangleTextInputColor() const
{
    return m_rectangleTextInput;
}

void ProductRead_ViewModel::setRectangleTextInputColor(const QColor &newRectangleTextInput)
{
    if (m_rectangleTextInput == newRectangleTextInput)
        return;
    m_rectangleTextInput = newRectangleTextInput;
    emit rectangleTextInputColorChanged();
}

QColor ProductRead_ViewModel::getRectangleInfoColor() const
{
    return m_rectangleInfoColor;
}

void ProductRead_ViewModel::setRectangleInfoColor(const QColor &newRectangleInfoColor)
{
    if (m_rectangleInfoColor == newRectangleInfoColor)
        return;
    m_rectangleInfoColor = newRectangleInfoColor;
    emit rectangleInfoColorChanged();
}

QString ProductRead_ViewModel::getTextInfo() const
{
    return m_textInfo;
}

void ProductRead_ViewModel::setTextInfo(const QString &newTextInfo)
{
    if (m_textInfo == newTextInfo)
        return;
    m_textInfo = newTextInfo;
    emit textInfoChanged();
}

QColor ProductRead_ViewModel::getTextInfoColor() const
{
    return m_textInfoColor;
}

void ProductRead_ViewModel::setTextInfoColor(const QColor &newTextInfoColor)
{
    if (m_textInfoColor == newTextInfoColor)
        return;
    m_textInfoColor = newTextInfoColor;
    emit textInfoColorChanged();
}

bool ProductRead_ViewModel::getRectangleInfoVisible() const
{
    return m_rectangleInfoVisible;
}

void ProductRead_ViewModel::setRectangleInfoVisible(bool newRectangleInfoVisible)
{
    if (m_rectangleInfoVisible == newRectangleInfoVisible)
        return;
    m_rectangleInfoVisible = newRectangleInfoVisible;
    emit rectangleInfoVisibleChanged();
}

void ProductRead_ViewModel::okButtonClicked()
{
    setTextInputEnabled(false);
    setButtonOkEnabled(false);
    if(m_qrCode.length() == 12  ||   //1234567891SI
        m_qrCode.length() == 17 ||   //1234567891FT700SI
        m_qrCode.length() == 19 ||   //1234567891FT700 BSI
        m_qrCode.length() == 21 ||   //1234567891FT700PLUSSI
        m_qrCode.length() == 23 ||   //1234567891FT700PLUS BSI
        m_qrCode.length() == 20)     //1234567891FT70000000 || 1234567891FT700PLUS0
    {
        emit sendQrCodeToBackEnd(m_qrCode);
        m_closeWindowTimer.start(500);
    }
    else
    {
        setTextInputEnabled(true);
        setButtonOkEnabled(true);
        setButtonOkVisible(true);
        setRectangleInfoVisible(true);
        setRectangleTextInputColor("#ce1a23");
        setRectangleInfoColor("#ce1a23");
        setTextInfo("Código Inválido");
        setTextInfoColor("white");
        m_closeRecInfoTimer.start(2000);
    }
}

void ProductRead_ViewModel::okCompleteTestButtonClicked()
{
    if(m_qrCode.length() == 12  ||   //1234567891SI
        m_qrCode.length() == 17 ||   //1234567891FT700SI
        m_qrCode.length() == 19 ||   //1234567891FT700 BSI
        m_qrCode.length() == 21 ||   //1234567891FT700PLUSSI
        m_qrCode.length() == 23 ||   //1234567891FT700PLUS BSI
        m_qrCode.length() == 20)     //1234567891FT70000000 || 1234567891FT700PLUS0
    {
        setTextInputEnabled(false);
        setTextInputVisible(true);
        setButtonOkEnabled(false);
        setButtonOkVisible(false);
        setRectangleInfoVisible(false);
        // setStartButtonVisible(false);
        emit sendQrCodeToBackEnd(m_qrCode);
        emit sendSetColorIconFT700();
        //emit sendSetFT700TextCOM("Conectando...");
        emit sendSetFT700TextCOM(tr("Conectando..."));
        emit sendMessageToTextBox("Conectando no FTDI...");
        // setQrCode("");
    }
    else
    {
        setTextInputEnabled(true);
        setButtonOkEnabled(true);
        setButtonOkVisible(true);
        setRectangleInfoVisible(true);
        setRectangleTextInputColor("#ce1a23");
        setRectangleInfoColor("#ce1a23");
        setTextInfo("Código Inválido");
        setTextInfoColor("white");
        m_closeRecInfoTimer.start(2000);
    }
}

void ProductRead_ViewModel::refreshButtonClicked()
{
    setTextInputEnabled(true);
    setRectangleInfoVisible(false);
    setRectangleTextInputColor("white");
    setTextInfoColor("black");
    setTextInfo("");
    setQrCode("");
    setButtonOkEnabled(true);
}

void ProductRead_ViewModel::closeWindow()
{
    setTextInputEnabled(true);
    setRectangleInfoVisible(false);
    setRectangleTextInputColor("white");
    setTextInfoColor("black");
    setTextInfo("");
    setQrCode("");
    setButtonOkEnabled(true);
    emit closeWindowSignal();
    m_closeWindowTimer.stop();
}

void ProductRead_ViewModel::closeRecInfo()
{
    setRectangleInfoVisible(false);
    setRectangleTextInputColor("white");
}

bool ProductRead_ViewModel::textInputVisible() const
{
    return m_textInputVisible;
}

void ProductRead_ViewModel::setTextInputVisible(bool newTextInputVisible)
{
    if (m_textInputVisible == newTextInputVisible)
        return;
    m_textInputVisible = newTextInputVisible;
    emit textInputVisibleChanged();
}

bool ProductRead_ViewModel::buttonOkVisible() const
{
    return m_buttonOkVisible;
}

void ProductRead_ViewModel::setButtonOkVisible(bool newButtonOkVisible)
{
    if (m_buttonOkVisible == newButtonOkVisible)
        return;
    m_buttonOkVisible = newButtonOkVisible;
    emit buttonOkVisibleChanged();
}

void ProductRead_ViewModel::errorMessage(QString message)
{
    setRectangleInfoVisible(true);
    setRectangleInfoColor("#ce1a23");
    setTextInfo(message);
    setTextInfoColor("white");
    m_closeRecInfoTimer.start(5000);
    emit resetTestAfterError();
}
