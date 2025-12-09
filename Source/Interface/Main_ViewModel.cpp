#include "Main_ViewModel.h"



Main_ViewModel::Main_ViewModel(/*QQmlApplicationEngine *engine,*/
                             Devices_Controller *controller,
                             QObject *parent)
    : QObject(parent),
    m_controller(controller),
    m_testList_ViewModel(controller, this),
    m_testResult_ViewModel(controller)
{
    connect(controller,               &Devices_Controller::sendMessageToTextBox,              this,                     &Main_ViewModel::settextBoxPrincipalSet);
    connect(controller,               &Devices_Controller::setProgressBarValue,               this,                     &Main_ViewModel::setProgressBarValue);
    connect(controller,               &Devices_Controller::setPartialTestProgressBarValue,    this,                     &Main_ViewModel::setPartialTestsProgressBarValue);
    connect(controller,               &Devices_Controller::testExecFinished,                  this,                     &Main_ViewModel::slot_TestExecFinished);
    connect(controller,               &Devices_Controller::setSecondProgressBarValue,         this,                     &Main_ViewModel::setSecondProgressBarValue);
    connect(controller,               &Devices_Controller::callProductScreen,                 this,                     &Main_ViewModel::callProductScreen);
    connect(controller,               &Devices_Controller::callSerialScreen,                  this,                     &Main_ViewModel::callSerialScreen);
    connect(controller,               &Devices_Controller::changeColors,                      this,                     &Main_ViewModel::changeColors);
    connect(controller,               &Devices_Controller::resetColors,                       this,                     &Main_ViewModel::resetColors);
    connect(controller,               &Devices_Controller::tcpConnectionExists,               this,                     &Main_ViewModel::onTcpConnectionExists);
    connect(controller,               &Devices_Controller::apiStatusChanged,                  this,                     &Main_ViewModel::setApiStatus);
    connect(controller,               &Devices_Controller::serialConnectionExists,            this,                     &Main_ViewModel::onTcpConnectionExists);
    connect(controller,               &Devices_Controller::sendCOMPortToRobotText,            this,                     &Main_ViewModel::setTextCOMRobot);
    connect(controller,               &Devices_Controller::sendCOMPortToFT700,                this,                     &Main_ViewModel::setTextCOMFT700);
    connect(controller,               &Devices_Controller::setChangeIconCOMRobot,             this,                     &Main_ViewModel::changeIconCOMRobot);
    connect(controller,               &Devices_Controller::setChangeIconCOMFT700,             this,                     &Main_ViewModel::changeIconCOMFT700);
    connect(controller,               &Devices_Controller::sendTextToSerialNumber,            this,                     &Main_ViewModel::setTextSerialNumber);
    connect(controller,               &Devices_Controller::sendTextToQrCode,                  this,                     &Main_ViewModel::setTextqrCode);
    connect(controller,               &Devices_Controller::startButtonVisibleChanged,         this,                     &Main_ViewModel::changeStartButtonVisible);
    connect(controller,               &Devices_Controller::sendInfoMsg,                       this,                     &Main_ViewModel::sendInfoMsg);
    connect(controller,               &Devices_Controller::setCancelButtonEnable,             this,                     &Main_ViewModel::cancelButtonEnableSet);
    connect(controller,               &Devices_Controller::setCancelButtonOpacity,            this,                     &Main_ViewModel::cancelButtonOpacitySet);
    connect(&m_login_ViewModel,       &Login_ViewModel::userIsLogged,                         this,                     &Main_ViewModel::loginValidation);
    connect(&m_productRead_ViewModel, &ProductRead_ViewModel::sendQrCodeToBackEnd,            this,                     &Main_ViewModel::sendQrCodeToBackEnd);
    connect(&m_productRead_ViewModel, &ProductRead_ViewModel::onOkCompleteTestButtonClicked,  this,                     &Main_ViewModel::onOkCompleteTestButtonClicked);
    connect(&m_productRead_ViewModel, &ProductRead_ViewModel::sendSetColorIconFT700,          this,                     &Main_ViewModel::sendSetColorIconFT700);
    connect(&m_productRead_ViewModel, &ProductRead_ViewModel::sendSetFT700TextCOM,            this,                     &Main_ViewModel::setTextCOMFT700);
    connect(&m_productRead_ViewModel, &ProductRead_ViewModel::resetTestAfterError,            this,                     &Main_ViewModel::slot_finishProductButtonClicked);
    connect(&m_productRead_ViewModel, &ProductRead_ViewModel::sendMessageToTextBox,           this,                     &Main_ViewModel::settextBoxPrincipalSet);
    connect(this,                     &Main_ViewModel::logoutExec,                            &m_login_ViewModel,       &Login_ViewModel::refreshButtonClicked);
    connect(this,                     &Main_ViewModel::sendInfoMsg,                           &m_productRead_ViewModel, &ProductRead_ViewModel::errorMessage);
    connect(this,                     &Main_ViewModel::setQrCode,                             &m_productRead_ViewModel, &ProductRead_ViewModel::setQrCode);

    m_progressBarValue = 0;
    m_partialTestsProgressBarValue = 0;
    m_secondProgressBarValue = 0;
    m_textBoxPrincipal = "Conectando no Braço Robótico...";
    // m_apiStatusText = "API Offline";
   // m_textCOMRobot = "Conectando...";
    m_textCOMRobot = tr("Conectando...");
    m_textCOMFT700 = "";
    m_iconCOMRobot = "qrc:/Icones/notcheck1.svg";
    m_iconCOMFT700 = "qrc:/Icones/notcheck1.svg";
    m_iconColorCOMRobot = "#CE1A23";
    m_iconColorCOMFT700 = "grey";// "#CE1A23";
    m_textSerialNumber = "FFFFFFFFFFFFFFFFFFFF";
    m_textqrCode = "FFFFFFFFFFFFFFFFFFFF";

    m_checkError                    = true;
    m_wifiState                     = false;
    m_bluetooth                     = false;
    m_resetButtonState              = false;
    m_startButtonState              = false;
    m_startButtonEnable             = true;
    m_cancelButtonState             = false;
    m_cancelButtonEnable            = false;
    m_cancelButtonOpacity           = 1;
    m_errorListButtonState          = false;
    m_partialTestButtonState        = false;
    m_wifiButtonState               = false;
    m_configButtonState             = false;
    m_readProductButtonEnable       = false;
    m_readProductButtonVisible      = true;
    m_identifierTextInputEnabled    = false;
    m_identifierEditButtomEnabled   = true;
    m_identifierOkButtomEnabled     = false;
    m_topButtons                    = true;
    m_completeTest                  = false;
    m_finishProductButtonEnable     = true;
    m_finishProductButtonVisible    = false;
//    m_switchThemeChecked = true;
}


bool Main_ViewModel::wifiStateGet() const
{
    return m_wifiState;
}

void Main_ViewModel::wifiStateSet(bool newWifiState)
{
    m_wifiState = newWifiState;
    emit wifiStateChanged();
}

bool Main_ViewModel::resetButtonVisibleGet() const
{
    return m_resetButtonState;
}

void Main_ViewModel::resetButtonVisibleSet(bool newButtonVisibleSet)
{
    m_resetButtonState = newButtonVisibleSet;
    emit resetButtonVisibleChanged();
}

bool Main_ViewModel::startButtonVisibleGet() const
{
    return m_startButtonState;
}

void Main_ViewModel::startButtonVisibleSet(bool newButtonVisibleSet)
{
    m_startButtonState = newButtonVisibleSet;
    emit startButtonVisibleChanged();
}

bool Main_ViewModel::cancelButtonVisibleGet() const
{
    return m_cancelButtonState;
}

void Main_ViewModel::cancelButtonVisibleSet(bool newButtonVisibleSet)
{
    m_cancelButtonState = newButtonVisibleSet;
    emit cancelButtonVisibleChanged();
}

bool Main_ViewModel::cancelButtonEnable() const
{
    return m_cancelButtonEnable;
}

void Main_ViewModel::cancelButtonEnableSet(bool newCancelButtonEnableGet)
{
    m_cancelButtonEnable = newCancelButtonEnableGet;
    emit cancelButtonEnableChanged();
}

float Main_ViewModel::cancelButtonOpacity() const
{
    return m_cancelButtonOpacity;
}

void Main_ViewModel::cancelButtonOpacitySet(float newCancelButtonOpacity)
{
    m_cancelButtonOpacity = newCancelButtonOpacity;
    emit cancelButtonOpacityChanged();
}

bool Main_ViewModel::errorListButtonVisibleGet() const
{
    return m_errorListButtonState;
}

void Main_ViewModel::errorListButtonVisibleSet(bool newButtonVisibleSet)
{
    m_errorListButtonState = newButtonVisibleSet;
    emit errorListButtonVisibleChanged();
}

bool Main_ViewModel::partialTestButtonVisibleGet() const
{
    return m_partialTestButtonState;
}

void Main_ViewModel::partialTestButtonVisibleSet(bool newButtonVisibleSet)
{
    m_partialTestButtonState = newButtonVisibleSet;
    emit partialTestButtonVisibleChanged();
}

bool Main_ViewModel::configButtonVisibleGet() const
{
    return m_configButtonState;
}

void Main_ViewModel::configButtonVisibleSet(bool newButtonVisibleSet)
{
    m_configButtonState = newButtonVisibleSet;
    emit configButtonVisibleChanged();
}

bool Main_ViewModel::wifiButtonEnableGet() const
{
    return m_wifiButtonState;
}

void Main_ViewModel::wifiButtonEnableSet(bool newButtonVisibleSet)
{
    m_wifiButtonState = newButtonVisibleSet;
    emit wifiButtonEnableChanged();
}

bool Main_ViewModel::bluetoothGet() const
{
    return m_bluetooth;
}

void Main_ViewModel::bluetoothSet(bool newBluetooth)
{
    m_bluetooth = newBluetooth;
    emit bluetoothChanged();
}

float Main_ViewModel::progressBarValueGet() const
{
    return m_progressBarValue;
}

float Main_ViewModel::partialTestsProgressBarValueGet() const
{
    return m_partialTestsProgressBarValue;
}

bool Main_ViewModel::checkErrorGet() const
{
    return m_checkError;
}

void Main_ViewModel::checkErrorSet(bool newCheckErrorValue)
{
    m_checkError = newCheckErrorValue;
    emit checkErrorChanged();
}

void Main_ViewModel::setProgressBarValue(float newProgressBarValue)
{
    if (m_progressBarValue == newProgressBarValue)
        return;
    m_progressBarValue = newProgressBarValue;
    emit progressBarValueChanged();
}

void Main_ViewModel::setPartialTestsProgressBarValue(float newProgressBarValue)
{
    if (m_partialTestsProgressBarValue == newProgressBarValue)
        return;
    m_partialTestsProgressBarValue = newProgressBarValue;
    emit partialTestsProgressBarValueChanged();
}

QString Main_ViewModel::textBoxPrincipalGet() const {
    return m_textBoxPrincipal;
}

void Main_ViewModel::settextBoxPrincipalSet(QString newTextBoxText)
{
    m_textBoxPrincipal = newTextBoxText;
    emit textBoxPrincipalChanged();
}

void Main_ViewModel::slot_TesteStateMachine_Start()
{
    m_controller->Tester_Get()->slot_TestMachine_Start();
    cancelButtonVisibleSet(true);
    startButtonVisibleSet(false);
    // m_productRead_ViewModel.setTextInputEnabled(false);    
    // m_productRead_ViewModel.setButtonOkEnabled(false);
    // m_productRead_ViewModel.setButtonOkVisible(false);
}

void Main_ViewModel::slot_TesteStateMachine_ResetButton()
{
    m_controller->Tester_Get()->slot_TestMachine_Reset();
    startButtonVisibleSet(true);
    errorListButtonVisibleSet(false);
    resetButtonVisibleSet(false);
    setFinishProductButtonVisible(false);
    // m_productRead_ViewModel.setTextInputEnabled(true);
    // m_productRead_ViewModel.setButtonOkEnabled(true);
    m_productRead_ViewModel.setButtonOkVisible(false);
}

void Main_ViewModel::slot_TestStateMachine_NewProduct()
{
    m_controller->Tester_Get()->slot_TestMachine_NewProduct();
    setReadProductButtonVisible(true);
    startButtonVisibleSet(false);
    errorListButtonVisibleSet(false);
    resetButtonVisibleSet(false);
}

void Main_ViewModel::slot_CancelButtonClicked()
{
    m_controller->Tester_Get()->signal_CancelButtonClicked();
    // settextBoxPrincipalSet("Teste Cancelado.");
    // changeColors(true);
    resetButtonVisibleSet(true);
    errorListButtonVisibleSet(true);
    setFinishProductButtonVisible(true);
    cancelButtonVisibleSet(false);
    startButtonVisibleSet(false);
}

void Main_ViewModel::slot_finishProductButtonClicked()
{
    m_controller->Tester_Get()->slot_TestMachine_Finished();
    setFinishProductButtonVisible(false);
    resetButtonVisibleSet(false);
    errorListButtonVisibleSet(false);
    setReadProductButtonVisible(false);
    cancelButtonVisibleSet(false);
    m_productRead_ViewModel.setButtonOkVisible(true);
    m_productRead_ViewModel.setButtonOkEnabled(true);
    m_productRead_ViewModel.setTextInputVisible(true);
    m_productRead_ViewModel.setTextInputEnabled(true);
    emit setQrCode("");
    // settextBoxPrincipalSet("Leia o QR Code do Produto ou PCB Para Iniciar o Teste.");
    // resetColors();
}

void Main_ViewModel::slot_serialConfirmButtonClicked()
{
    m_controller->Tester_Get()->slot_serialConfirm();
}

void Main_ViewModel::slot_serialDeclineButtonClicked()
{
    m_controller->Tester_Get()->slot_serialDecline();
}

void Main_ViewModel::slot_TestExecFinished()
{
    resetButtonVisibleSet(true);
    errorListButtonVisibleSet(true);
    setFinishProductButtonVisible(true);
    cancelButtonVisibleSet(false);
    startButtonVisibleSet(false);
}

void Main_ViewModel::slot_CompleteTest()
{
    m_controller->Tester_Get()->slot_CompleteTest();
}

void Main_ViewModel::slot_GetCheckboxIndex(int index)
{
    qDebug() << "Foi clicado no item" << index << "da lista";
}

TestList_ViewModel *Main_ViewModel::testList()
{
    return &m_testList_ViewModel;
}

TestResult_ViewModel *Main_ViewModel::testResultList()
{
    return &m_testResult_ViewModel;
}

Login_ViewModel *Main_ViewModel::loginVM()
{
    return &m_login_ViewModel;
}

ProductRead_ViewModel *Main_ViewModel::productReadVM()
{
    return &m_productRead_ViewModel;
}

Colorconfig_ViewModel *Main_ViewModel::colorConfigVM()
{
    return &m_colorConfig_ViewModel;
}

WiFi_ViewModel *Main_ViewModel::wifiVM()
{
    return &m_wifiVM;
}

void Main_ViewModel::setFinishProductButtonEnable(bool newFinishProductButtonEnable)
{
    if (m_finishProductButtonEnable == newFinishProductButtonEnable)
        return;
    m_finishProductButtonEnable = newFinishProductButtonEnable;
    emit finishProductButtonEnableChanged();
}

void Main_ViewModel::loginValidation(bool loginStatus)
{
    if(loginStatus)
    {
        wifiButtonEnableSet(false);
        configButtonVisibleSet(true);
        partialTestButtonVisibleSet(false);
        emit validLogin();
    }
    else
    {
        wifiButtonEnableSet(false);
        configButtonVisibleSet(false);
        partialTestButtonVisibleSet(false);
    }
}

void Main_ViewModel::sendQrCodeToBackEnd(QString qrCode)
{
    if(m_completeTest)
    {
        cancelButtonVisibleSet(false);
        // startButtonVisibleSet(true);
        m_controller->Tester_Get()->qrCodeHandler(qrCode);
    }
    else
    {
        setReadProductButtonVisible(false);
        cancelButtonVisibleSet(true);
        cancelButtonEnableSet(false);
        cancelButtonOpacitySet(0.6);
        // startButtonVisibleSet(true);
        m_controller->Tester_Get()->qrCodeHandler(qrCode);
    }
}

void Main_ViewModel::sendSetColorIconFT700()
{
    changeIconCOMFT700(false);
}

void Main_ViewModel::onOkCompleteTestButtonClicked()
{
    //m_controller->Tester_Get()->slot_TestMachine_Start();
    //m_controller->Tester_Get()->slot_CompleteTest();

    // cancelButtonVisibleSet(true);
    startButtonVisibleSet(false);
}

bool Main_ViewModel::completeTestGet() const
{
    return m_completeTest;
}

void Main_ViewModel::completeTestSet(bool newCompleteTest)
{
    if (m_completeTest == newCompleteTest)
        return;
    m_completeTest = newCompleteTest;
    emit completeTestChanged();
}

void Main_ViewModel::userLogout()
{
    loginValidation(false);
    emit logoutExec();
}

void Main_ViewModel::slot_readProductButtonClicked()
{
    emit callProductScreen();
}

bool Main_ViewModel::readProductButtonEnable() const
{
    return m_readProductButtonEnable;
}

void Main_ViewModel::setReadProductButtonEnable(bool newReadProductButtonEnable)
{
    if (m_readProductButtonEnable == newReadProductButtonEnable)
        return;
    m_readProductButtonEnable = newReadProductButtonEnable;
    emit readProductButtonEnableChanged();
}

bool Main_ViewModel::startButtonEnable() const
{
    return m_startButtonEnable;
}

void Main_ViewModel::setStartButtonEnable(bool newStartButtonEnable)
{
    if (m_startButtonEnable == newStartButtonEnable)
        return;
    m_startButtonEnable = newStartButtonEnable;
    emit startButtonEnableChanged();
}

bool Main_ViewModel::readProductButtonVisible() const
{
    return m_readProductButtonVisible;
}

void Main_ViewModel::setReadProductButtonVisible(bool newReadProductButtonVisible)
{
    if (m_readProductButtonVisible == newReadProductButtonVisible)
        return;
    m_readProductButtonVisible = newReadProductButtonVisible;
    emit readProductButtonVisibleChanged();
}

void Main_ViewModel::colorState()
{
    setSwitchThemeChecked(!m_switchThemeChecked);
    m_colorConfig_ViewModel.switchState(m_switchThemeChecked);
}

void Main_ViewModel::identifierOkButtomClicked()
{
    setIdentifierEditButtomEnabled(true);
    setIdentifierOkButtomEnabled(false);
    setIdentifierTextInputEnabled(false);
    m_controller->ConfigController_Get()->setIdentifier("TesterVision-" + m_identifierValue);
}

void Main_ViewModel::identifierEditButtomClicked()
{
    setIdentifierEditButtomEnabled(false);
    setIdentifierOkButtomEnabled(true);
    setIdentifierTextInputEnabled(true);
}

void Main_ViewModel::changeColors(bool anyFail)
{
    m_colorConfig_ViewModel.changeColor(anyFail);
    emit signalChangeColors();
}

void Main_ViewModel::resetColors()
{
    m_colorConfig_ViewModel.resetColors();
}

bool Main_ViewModel::getSwitchThemeChecked() const
{
    return m_switchThemeChecked;
}

void Main_ViewModel::setSwitchThemeChecked(bool newSwitchThemeChecked)
{
    if (m_switchThemeChecked == newSwitchThemeChecked)
        return;
    m_switchThemeChecked = newSwitchThemeChecked;
    m_controller->ConfigController_Get()->setDarkThemeEnabled(m_switchThemeChecked);
    emit switchThemeCheckedChanged();
}

float Main_ViewModel::secondProgressBarValue() const
{
    return m_secondProgressBarValue;
}

void Main_ViewModel::setSecondProgressBarValue(float newSecondProgressBarValue)
{
    if (m_secondProgressBarValue == newSecondProgressBarValue)
        return;
    m_secondProgressBarValue = newSecondProgressBarValue;
    emit secondProgressBarValueChanged();
}

QString Main_ViewModel::identifierValue() const
{
    return m_identifierValue;
}

void Main_ViewModel::setIdentifierValue(const QString &newIdentifierValue)
{
    if (m_identifierValue == newIdentifierValue)
        return;
    m_identifierValue = newIdentifierValue;
    emit identifierValueChanged();
}

bool Main_ViewModel::identifierTextInputEnabled() const
{
    return m_identifierTextInputEnabled;
}

void Main_ViewModel::setIdentifierTextInputEnabled(bool newIdentifierTextInputEnabled)
{
    if (m_identifierTextInputEnabled == newIdentifierTextInputEnabled)
        return;
    m_identifierTextInputEnabled = newIdentifierTextInputEnabled;
    emit identifierTextInputEnabledChanged();
}

bool Main_ViewModel::identifierOkButtomEnabled() const
{
    return m_identifierOkButtomEnabled;
}

void Main_ViewModel::setIdentifierOkButtomEnabled(bool newIdentifierOkButtomEnabled)
{
    if (m_identifierOkButtomEnabled == newIdentifierOkButtomEnabled)
        return;
    m_identifierOkButtomEnabled = newIdentifierOkButtomEnabled;
    emit identifierOkButtomEnabledChanged();
}

bool Main_ViewModel::identifierEditButtomEnabled() const
{
    return m_identifierEditButtomEnabled;
}

void Main_ViewModel::setIdentifierEditButtomEnabled(bool newIdentifierEditButtomEnabled)
{
    if (m_identifierEditButtomEnabled == newIdentifierEditButtomEnabled)
        return;
    m_identifierEditButtomEnabled = newIdentifierEditButtomEnabled;
    emit identifierEditButtomEnabledChanged();
}

bool Main_ViewModel::getTopButtons() const
{
    return m_topButtons;
}

void Main_ViewModel::setTopButtons(bool newTopButtons)
{
    if (m_topButtons == newTopButtons)
        return;
    m_topButtons = newTopButtons;
    emit topButtonsChanged();
}

void Main_ViewModel::onTcpConnectionExists()
{
    setReadProductButtonEnable(true);
    m_productRead_ViewModel.setButtonOkEnabled(true);
    m_productRead_ViewModel.setTextInputEnabled(true);
}

bool Main_ViewModel::finishProductButtonVisible() const
{
    return m_finishProductButtonVisible;
}

void Main_ViewModel::setFinishProductButtonVisible(bool newFinishProductButtonVisible)
{
    if (m_finishProductButtonVisible == newFinishProductButtonVisible)
        return;
    m_finishProductButtonVisible = newFinishProductButtonVisible;
    emit finishProductButtonVisibleChanged();
}

bool Main_ViewModel::finishProductButtonEnable() const
{
    return m_finishProductButtonEnable;
}

QString Main_ViewModel::apiStatusText() const
{
    return m_apiStatusText;
}

void Main_ViewModel::setApiStatusText(const QString &newApiStatusText)
{
    if (m_apiStatusText == newApiStatusText)
        return;
    m_apiStatusText = newApiStatusText;
    emit apiStatusTextChanged();
}

void Main_ViewModel::setApiStatus(bool status)
{
    if(status == true)
    {
        setApiStatusText("API Online");
        m_colorConfig_ViewModel.setApiStatusColor("#22bc2f");
    }
    else
    {
        setApiStatusText("API Offline");
        m_colorConfig_ViewModel.setApiStatusColor("#CE1A23");
    }
}

void Main_ViewModel::changeStartButtonVisible(bool visible)
{
    startButtonVisibleSet(visible);
}

QString Main_ViewModel::textCOMRobot() const
{
    return m_textCOMRobot;
}

void Main_ViewModel::setTextCOMRobot(const QString &newTextCOMRobot)
{
    if (m_textCOMRobot == newTextCOMRobot)
        return;
    m_textCOMRobot = newTextCOMRobot;
    emit textCOMRobotChanged();
}

QString Main_ViewModel::textCOMFT700() const
{
    return m_textCOMFT700;
}

void Main_ViewModel::setTextCOMFT700(const QString &newTextCOMFT700)
{
    if (m_textCOMFT700 == newTextCOMFT700)
        return;
    m_textCOMFT700 = newTextCOMFT700;
    emit textCOMFT700Changed();
}

QUrl Main_ViewModel::iconCOMRobot() const
{
    return m_iconCOMRobot;
}

void Main_ViewModel::setIconCOMRobot(const QUrl &newIconCOMRobot)
{
    if (m_iconCOMRobot == newIconCOMRobot)
        return;
    m_iconCOMRobot = newIconCOMRobot;
    emit iconCOMRobotChanged();
}

QUrl Main_ViewModel::iconCOMFT700() const
{
    return m_iconCOMFT700;
}

void Main_ViewModel::setIconCOMFT700(const QUrl &newIconCOMFT700)
{
    if (m_iconCOMFT700 == newIconCOMFT700)
        return;
    m_iconCOMFT700 = newIconCOMFT700;
    emit iconCOMFT700Changed();
}

QColor Main_ViewModel::iconColorCOMRobot() const
{
    return m_iconColorCOMRobot;
}

void Main_ViewModel::setIconColorCOMRobot(const QColor &newIconColorCOMRobot)
{
    if (m_iconColorCOMRobot == newIconColorCOMRobot)
        return;
    m_iconColorCOMRobot = newIconColorCOMRobot;
    emit iconColorCOMRobotChanged();
}

QColor Main_ViewModel::iconColorCOMFT700() const
{
    return m_iconColorCOMFT700;
}

void Main_ViewModel::setIconColorCOMFT700(const QColor &newIconColorCOMFT700)
{
    if (m_iconColorCOMFT700 == newIconColorCOMFT700)
        return;
    m_iconColorCOMFT700 = newIconColorCOMFT700;
    emit iconColorCOMFT700Changed();
}

void Main_ViewModel::changeIconCOMRobot(bool connected)
{
    QUrl passIcon("qrc:/Icones/check1.svg");
    QUrl failIcon("qrc:/Icones/notcheck1.svg");
    QColor passColor("#22BC2F");
    QColor failColor("#CE1A23");

    if(connected)
    {
        setIconCOMRobot(passIcon);
        setIconColorCOMRobot(passColor);
    }
    else
    {
        setIconCOMRobot(failIcon);
        setIconColorCOMRobot(failColor);
    }
}

void Main_ViewModel::changeIconCOMFT700(bool connected)
{
    QUrl passIcon("qrc:/Icones/check1.svg");
    QUrl failIcon("qrc:/Icones/notcheck1.svg");
    QColor passColor("#22BC2F");
    QColor failColor("#CE1A23");

    if(connected)
    {
        setIconCOMFT700(passIcon);
        setIconColorCOMFT700(passColor);
    }
    else
    {
        setIconCOMFT700(failIcon);
        setIconColorCOMFT700(failColor);
    }
}

QString Main_ViewModel::textSerialNumber() const
{
    return m_textSerialNumber;
}

void Main_ViewModel::setTextSerialNumber(const QString &newTextSerialNumber)
{
    if (m_textSerialNumber == newTextSerialNumber)
        return;
    m_textSerialNumber = newTextSerialNumber;
    emit textSerialNumberChanged();
}

QString Main_ViewModel::textqrCode() const
{
    return m_textqrCode;
}

void Main_ViewModel::setTextqrCode(const QString &newTextqrCode)
{
    if (m_textqrCode == newTextqrCode)
        return;
    m_textqrCode = newTextqrCode;
    emit textqrCodeChanged();
}
// Reaplica traduções para textos definidos em C++ quando o idioma muda.
// Evita sobrescrever textos que foram alterados em runtime ao checar variantes.
void Main_ViewModel::onLanguageChanged()
{
    // 1) Robot COM Port (texto pequeno)
    if (m_textCOMRobot == tr("Conectando...") ||
        m_textCOMRobot == "Conectando..." ||
        m_textCOMRobot == "Connecting..." )
    {
        m_textCOMRobot = tr("Conectando...");
        emit textCOMRobotChanged();
    }

    // 2) FT700 COM Port (caso você tenha um default também)
    if (m_textCOMFT700 == tr("Conectando...") ||
        m_textCOMFT700 == "Conectando..." ||
        m_textCOMFT700 == "Connecting..." )
    {
        m_textCOMFT700 = tr("Conectando...");
        emit textCOMFT700Changed();
    }

    // 3) Text box principal (mensagem de status grande)
    if (m_textBoxPrincipal == tr("Conectando no Braço Robótico...") ||
        m_textBoxPrincipal == "Conectando no Braço Robótico..." ||
        m_textBoxPrincipal == "Connecting to the Robotic Arm..." )
    {
        m_textBoxPrincipal = tr("Conectando no Braço Robótico...");
        emit textBoxPrincipalChanged();
    }

    // 4) API status text (Online / Offline)
    //    Ajuste aqui se você mantiver lógica com booleano de apiStatus em outro lugar.
    if (m_apiStatusText == "API Offline" ||
        m_apiStatusText == "API Online" ||
        m_apiStatusText == tr("API Offline") ||
        m_apiStatusText == tr("API Online"))
    {
        // Se você tem uma função/flag que indica status, prefira setar por ela.
        // Aqui vamos apenas reaplicar a tradução conservadora:
        if (m_apiStatusText.contains("Offline") || m_apiStatusText == "API Offline")
            setApiStatusText(tr("API Offline"));
        else
            setApiStatusText(tr("API Online"));
    }

    // 5) Outros textos fixos definidos em C++ que queira retraduzir:
    //    Adicione blocos semelhantes para cada propriedade que você precisa reavaliar.
}


