#ifndef MAINVIEWMODEL_H
#define MAINVIEWMODEL_H

#include "Devices_Controller.h"
#include "TestList_ViewModel.h"
#include "TestResult_ViewModel.h"
#include "Login_ViewModel.h"
#include "ProductRead_ViewModel.h"
#include "Colorconfig_ViewModel.h"
#include "WiFi_ViewModel.h"
#include "qobjectdefs.h"
#include <QObject>

class Main_ViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(float                      progressBarValue                READ    progressBarValueGet                 WRITE   setProgressBarValue                 NOTIFY  progressBarValueChanged)
    Q_PROPERTY(float                      partialTestsProgressBarValue    READ    partialTestsProgressBarValueGet     WRITE   setPartialTestsProgressBarValue     NOTIFY  partialTestsProgressBarValueChanged)
    Q_PROPERTY(float                      secondProgressBarValue          READ    secondProgressBarValue              WRITE   setSecondProgressBarValue           NOTIFY  secondProgressBarValueChanged)
    Q_PROPERTY(float                      cancelButtonOpacity             READ    cancelButtonOpacity                 WRITE   cancelButtonOpacitySet              NOTIFY  cancelButtonOpacityChanged);
    Q_PROPERTY(bool                       completeTest                    READ    completeTestGet                     WRITE   completeTestSet                     NOTIFY  completeTestChanged)
    Q_PROPERTY(bool                       checkError                      READ    checkErrorGet                       WRITE   checkErrorSet                       NOTIFY  checkErrorChanged)
    Q_PROPERTY(bool                       wifiState                       READ    wifiStateGet                        WRITE   wifiStateSet                        NOTIFY  wifiStateChanged)
    Q_PROPERTY(bool                       bluetooth                       READ    bluetoothGet                        WRITE   bluetoothSet                        NOTIFY  bluetoothChanged)
    Q_PROPERTY(bool                       resetButtonVisible              READ    resetButtonVisibleGet               WRITE   resetButtonVisibleSet               NOTIFY  resetButtonVisibleChanged)
    Q_PROPERTY(bool                       startButtonVisible              READ    startButtonVisibleGet               WRITE   startButtonVisibleSet               NOTIFY  startButtonVisibleChanged)
    Q_PROPERTY(bool                       startButtonEnable               READ    startButtonEnable                   WRITE   setStartButtonEnable                NOTIFY  startButtonEnableChanged)
    Q_PROPERTY(bool                       finishProductButtonVisible      READ    finishProductButtonVisible          WRITE   setFinishProductButtonVisible       NOTIFY  finishProductButtonVisibleChanged)
    Q_PROPERTY(bool                       cancelButtonVisible             READ    cancelButtonVisibleGet              WRITE   cancelButtonVisibleSet              NOTIFY  cancelButtonVisibleChanged)
    Q_PROPERTY(bool                       cancelButtonEnable              READ    cancelButtonEnable                  WRITE   cancelButtonEnableSet               NOTIFY  cancelButtonEnableChanged)
    Q_PROPERTY(bool                       errorListButtonVisible          READ    errorListButtonVisibleGet           WRITE   errorListButtonVisibleSet           NOTIFY  errorListButtonVisibleChanged)
    Q_PROPERTY(bool                       partialTestButtonVisible        READ    partialTestButtonVisibleGet         WRITE   partialTestButtonVisibleSet         NOTIFY  partialTestButtonVisibleChanged)
    Q_PROPERTY(bool                       configButtonVisible             READ    configButtonVisibleGet              WRITE   configButtonVisibleSet              NOTIFY  configButtonVisibleChanged)
    Q_PROPERTY(bool                       wifiButtonEnable                READ    wifiButtonEnableGet                 WRITE   wifiButtonEnableSet                 NOTIFY  wifiButtonEnableChanged)
    Q_PROPERTY(bool                       readProductButtonVisible        READ    readProductButtonVisible            WRITE   setReadProductButtonVisible         NOTIFY  readProductButtonVisibleChanged)
    Q_PROPERTY(bool                       readProductButtonEnable         READ    readProductButtonEnable             WRITE   setReadProductButtonEnable          NOTIFY  readProductButtonEnableChanged)
    Q_PROPERTY(bool                       switchThemeChecked              READ    getSwitchThemeChecked               WRITE   setSwitchThemeChecked               NOTIFY  switchThemeCheckedChanged)
    Q_PROPERTY(bool                       identifierTextInputEnabled      READ    identifierTextInputEnabled          WRITE   setIdentifierTextInputEnabled       NOTIFY  identifierTextInputEnabledChanged)
    Q_PROPERTY(bool                       identifierOkButtomEnabled       READ    identifierOkButtomEnabled           WRITE   setIdentifierOkButtomEnabled        NOTIFY  identifierOkButtomEnabledChanged)
    Q_PROPERTY(bool                       identifierEditButtomEnabled     READ    identifierEditButtomEnabled         WRITE   setIdentifierEditButtomEnabled      NOTIFY  identifierEditButtomEnabledChanged)
    Q_PROPERTY(QString                    textBoxPrincipal                READ    textBoxPrincipalGet                 WRITE   settextBoxPrincipalSet              NOTIFY  textBoxPrincipalChanged)
    Q_PROPERTY(QString                    identifierValue                 READ    identifierValue                     WRITE   setIdentifierValue                  NOTIFY  identifierValueChanged)
    Q_PROPERTY(QString                    apiStatusText                   READ    apiStatusText                       WRITE   setApiStatusText                    NOTIFY  apiStatusTextChanged)
    Q_PROPERTY(QString                    textCOMRobot                    READ    textCOMRobot                        WRITE   setTextCOMRobot                     NOTIFY  textCOMRobotChanged)
    Q_PROPERTY(QString                    textCOMFT700                    READ    textCOMFT700                        WRITE   setTextCOMFT700                     NOTIFY  textCOMFT700Changed)
    Q_PROPERTY(QUrl                       iconCOMRobot                    READ    iconCOMRobot                        WRITE   setIconCOMRobot                     NOTIFY  iconCOMRobotChanged)
    Q_PROPERTY(QUrl                       iconCOMFT700                    READ    iconCOMFT700                        WRITE   setIconCOMFT700                     NOTIFY  iconCOMFT700Changed)
    Q_PROPERTY(QColor                     iconColorCOMRobot               READ    iconColorCOMRobot                   WRITE   setIconColorCOMRobot                NOTIFY  iconColorCOMRobotChanged)
    Q_PROPERTY(QColor                     iconColorCOMFT700               READ    iconColorCOMFT700                   WRITE   setIconColorCOMFT700                NOTIFY  iconColorCOMFT700Changed)
    Q_PROPERTY(QString                    textSerialNumber                READ    textSerialNumber                    WRITE   setTextSerialNumber                 NOTIFY  textSerialNumberChanged)
    Q_PROPERTY(QString                    textqrCode                      READ    textqrCode                          WRITE   setTextqrCode                       NOTIFY  textqrCodeChanged)
    Q_PROPERTY(TestList_ViewModel*        testList                        READ    testList                            CONSTANT)
    Q_PROPERTY(TestResult_ViewModel*      testResultList                  READ    testResultList                      CONSTANT)
    Q_PROPERTY(Login_ViewModel*           loginVM                         READ    loginVM                             CONSTANT)
    Q_PROPERTY(ProductRead_ViewModel*     productReadVM                   READ    productReadVM                       CONSTANT)
    Q_PROPERTY(Colorconfig_ViewModel*     colorConfigVM                   READ    colorConfigVM                       CONSTANT)
    Q_PROPERTY(WiFi_ViewModel*            wifiVM                          READ    wifiVM                              CONSTANT)

public:
    explicit Main_ViewModel(Devices_Controller *controller,
                            QObject *parent = nullptr);

    float progressBarValueGet() const;
    void setProgressBarValue(float newProgressBarValue);

    float partialTestsProgressBarValueGet() const;
    void setPartialTestsProgressBarValue(float newProgressBarValue);

    QString textBoxPrincipalGet() const;
    void settextBoxPrincipalSet(QString newTextBoxText);

    bool wifiStateGet() const;
    void wifiStateSet(bool newWifiStateSet);

    bool bluetoothGet() const;
    void bluetoothSet(bool newBluetooth);

    bool resetButtonVisibleGet() const;
    void resetButtonVisibleSet(bool newButtonVisibleSet);

    bool startButtonVisibleGet() const;
    void startButtonVisibleSet(bool newButtonVisibleSet);

    bool cancelButtonVisibleGet() const;
    void cancelButtonVisibleSet(bool newButtonVisibleSet);

    bool errorListButtonVisibleGet() const;
    void errorListButtonVisibleSet(bool newButtonVisibleSet);

    bool partialTestButtonVisibleGet() const;
    void partialTestButtonVisibleSet(bool newButtonVisibleSet);

    bool configButtonVisibleGet() const;
    void configButtonVisibleSet(bool newButtonVisibleSet);

    bool wifiButtonEnableGet() const;
    void wifiButtonEnableSet(bool newButtonVisibleSet);

    bool checkErrorGet() const;
    void checkErrorSet(bool newCheckErrorSetValue);

    Q_INVOKABLE void slot_TesteStateMachine_Start();

    Q_INVOKABLE void slot_TesteStateMachine_ResetButton();

    Q_INVOKABLE void slot_TestStateMachine_NewProduct();

    Q_INVOKABLE void slot_CancelButtonClicked();

    Q_INVOKABLE void slot_CompleteTest();

    Q_INVOKABLE void slot_GetCheckboxIndex(int index);

    Q_INVOKABLE void slot_TestExecFinished();

    Q_INVOKABLE void userLogout();

    Q_INVOKABLE void slot_readProductButtonClicked();

    Q_INVOKABLE void slot_finishProductButtonClicked();

    Q_INVOKABLE void slot_serialConfirmButtonClicked();

    Q_INVOKABLE void slot_serialDeclineButtonClicked();

    Q_INVOKABLE void colorState();

    Q_INVOKABLE void identifierOkButtomClicked();

    Q_INVOKABLE void identifierEditButtomClicked();

    void changeColors(bool anyFail);
    void resetColors();

    TestList_ViewModel *testList();

    TestResult_ViewModel *testResultList();

    Login_ViewModel *loginVM();

    ProductRead_ViewModel *productReadVM();

    Colorconfig_ViewModel *colorConfigVM();

    WiFi_ViewModel *wifiVM();

    void loginValidation(bool loginStatus);

    void sendQrCodeToBackEnd(QString qrCode);

    void sendSetColorIconFT700();

    void onOkCompleteTestButtonClicked();

    bool completeTestGet() const;
    void completeTestSet(bool newCompleteTest);

    bool readProductButtonEnable() const;
    void setReadProductButtonEnable(bool newReadProductButtonEnable);

    bool startButtonEnable() const;
    void setStartButtonEnable(bool newStartButtonEnable);

    bool readProductButtonVisible() const;
    void setReadProductButtonVisible(bool newReadProductButtonVisible);

    bool getSwitchThemeChecked() const;
    void setSwitchThemeChecked(bool newSwitchThemeChecked);

    float secondProgressBarValue() const;
    void setSecondProgressBarValue(float newSecondProgressBarValue);


    bool getTopButtons() const;
    void setTopButtons(bool newTopButtons);

    QString identifierValue() const;
    void setIdentifierValue(const QString &newIdentifierValue);

    bool identifierTextInputEnabled() const;
    void setIdentifierTextInputEnabled(bool newIdentifierTextInputEnabled);

    bool identifierOkButtomEnabled() const;
    void setIdentifierOkButtomEnabled(bool newIdentifierOkButtomEnabled);

    bool identifierEditButtomEnabled() const;
    void setIdentifierEditButtomEnabled(bool newIdentifierEditButtomEnabled);

    void onTcpConnectionExists();

    bool finishProductButtonVisible() const;
    void setFinishProductButtonVisible(bool newFinishProductButtonVisible);

    bool finishProductButtonEnable() const;
    void setFinishProductButtonEnable(bool newFinishProductButtonEnable);    

    QString apiStatusText() const;
    void setApiStatusText(const QString &newApiStatusText);

    void setApiStatus(bool status);
    
    QString textCOMRobot() const;
    void setTextCOMRobot(const QString &newTextCOMRobot);

    QString textCOMFT700() const;
    void setTextCOMFT700(const QString &newTextCOMFT700);

    QUrl iconCOMRobot() const;
    void setIconCOMRobot(const QUrl &newIconCOMRobot);

    QUrl iconCOMFT700() const;
    void setIconCOMFT700(const QUrl &newIconCOMFT700);

    QColor iconColorCOMRobot() const;
    void setIconColorCOMRobot(const QColor &newIconColorCOMRobot);

    QColor iconColorCOMFT700() const;
    void setIconColorCOMFT700(const QColor &newIconColorCOMFT700);

    void changeIconCOMRobot(bool connected);
    void changeIconCOMFT700(bool connected);
    void changeStartButtonVisible(bool visible);

    bool cancelButtonEnable() const;
    void cancelButtonEnableSet(bool newCancelButtonEnableGet);

    float cancelButtonOpacity() const;
    void cancelButtonOpacitySet(float newCancelButtonOpacity);

    QString textSerialNumber() const;
    void setTextSerialNumber(const QString &newTextSerialNumber);

    QString textqrCode() const;
    void setTextqrCode(const QString &newTextqrCode);

public slots:
    void onLanguageChanged();


signals:
    void progressBarValueChanged();
    void partialTestsProgressBarValueChanged();
    void textBoxPrincipalChanged();
    void wifiStateChanged();
    void resetButtonVisibleChanged();
    void startButtonVisibleChanged();
    void cancelButtonVisibleChanged();
    void errorListButtonVisibleChanged();
    void checkErrorChanged();
    void bluetoothChanged();
    void partialTestButtonVisibleChanged();
    void configButtonVisibleChanged();
    void wifiButtonEnableChanged();
    void completeTestChanged();

    void logoutExec();
    void validLogin();

    void callProductScreen();

    void callSerialScreen();

    void readProductButtonEnableChanged();

    void startButtonEnableChanged();

    void readProductButtonVisibleChanged();

    void switchThemeCheckedChanged();

    void secondProgressBarValueChanged();

    void signalChangeColors();

    void wifiVMChanged();

    void topButtonsChanged();

    void identifierValueChanged();

    void identifierTextInputEnabledChanged();

    void identifierOkButtomEnabledChanged();

    void identifierEditButtomEnabledChanged();

    void finishProductButtonVisibleChanged();

    void finishProductButtonEnableChanged();

    void apiStatusTextChanged();
    
    void textCOMRobotChanged();

    void textCOMFT700Changed();

    void iconCOMRobotChanged();

    void iconCOMFT700Changed();

    void iconColorCOMRobotChanged();

    void iconColorCOMFT700Changed();

    void sendInfoMsg(QString message);

    void setQrCode(QString QrCode);

    void cancelButtonEnableChanged();

    void cancelButtonOpacityChanged();

    void textSerialNumberChanged();

    void textqrCodeChanged();

private:
    float m_progressBarValue;
    float m_partialTestsProgressBarValue;
    QString m_textBoxPrincipal;
    bool m_checkError;
    bool m_wifiState;
    bool m_bluetooth;
    bool m_resetButtonState;
    bool m_startButtonState;
    bool m_cancelButtonState;
    bool m_errorListButtonState;
    bool m_partialTestButtonState;
    bool m_configButtonState;
    bool m_wifiButtonState;
    Devices_Controller* m_controller;
    TestList_ViewModel m_testList_ViewModel;
    TestResult_ViewModel m_testResult_ViewModel;
    Login_ViewModel m_login_ViewModel;
    ProductRead_ViewModel m_productRead_ViewModel;
    Colorconfig_ViewModel m_colorConfig_ViewModel;
    WiFi_ViewModel m_wifiVM;
    bool m_completeTest;
    bool m_readProductButtonEnable;
    bool m_startButtonEnable;
    bool m_readProductButtonVisible;
    bool m_switchThemeChecked;
    float m_secondProgressBarValue;
    QString m_identifierValue;
    bool m_identifierTextInputEnabled;
    bool m_identifierOkButtomEnabled;
    bool m_identifierEditButtomEnabled;
    bool m_topButtons;
    bool m_okButtomClicked;
    QString m_textCOMRobot;
    QString m_textCOMFT700;
    QString m_textSerialNumber;
    QString m_textqrCode;
    QUrl m_iconCOMRobot;
    QUrl m_iconCOMFT700;
    QColor m_iconColorCOMRobot;
    QColor m_iconColorCOMFT700;
    bool m_finishProductButtonVisible;
    bool m_finishProductButtonEnable;
    QString m_apiStatusText;
    bool m_cancelButtonEnable;
    bool m_cancelButtonVisible;
    float m_cancelButtonOpacity;
};

#endif // MAINVIEWMODEL_H
