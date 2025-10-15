#ifndef ITEST_H
#define ITEST_H

#include <QObject>
#include <QJsonObject>

class Test_Base : public QObject
{
    Q_OBJECT
public:
    enum TestTypeEnum
    {
        Test_Output,
        Test_Input,
        Test_Sensor,
        Test_Interface,
    };

    enum TestStateEnum
    {
        NotTested,
        Pass,
        Fail,
    };

    enum BoardTypeEnum
    {
        Placa_A,
        Placa_B
    };

    Test_Base(TestTypeEnum TestType) :
        m_testType{TestType}
    {

    }

    TestTypeEnum getType();
    virtual bool Timming_Proc(void) = 0;
    bool selected = false;
    QString groupName;
    QString name;
    QString errorDescription;
    QString lote;
    QString serie;
    QString testerId;

    TestStateEnum testState;

    BoardTypeEnum boardType;

private:
    TestTypeEnum m_testType;
signals:
    void sendMessageToTextBox(QString message);
    void testStateUpdate(TestStateEnum testState, QString groupName, QString name);
    void channelListUpdate(QString channel, QString groupName, QString name, QString errorDescription);
    void setSecondProgressBarValue(float value);
    void setCancelButtonEnable(bool enable);
    void setCancelButtonOpacity(float opacity);
};

class Output_Data : public Test_Base
{
public:
    Output_Data() :
        Test_Base(Test_Base::TestTypeEnum::Test_Output)
    {

    }

    QString outputType;
    int numberOfChannels;
    QString pullUpDn;
    QString ECUPullUpDn;
    QString loadType;
    QString testerHBState;
    QString PWMFreq;
    QString PWMDuty;
    QString individualTest;
    int individualTestChannel;
    int uperLimitNonAct;
    int lowerLimitNonAct;
    int uperLimitAct;
    int lowerLimitAct;

    QString testType;       //variável referente ao teste de saídas analogicas
    int lastChannel;        //variável referente ao teste de saídas analogicas

    //variáveis do teste de fontes internas
    float pvpwrUpper;
    float pvpwrLower;
    float vpiUpper;
    float vpiLower;
    float v5vsensorsUpper;
    float v5vsensorsLower;
    float v3v8interfaceUpper;
    float v3v8interfaceLower;
    float vccUpper;
    float vccLower;
    float vboostUpper;
    float vboostLower;
    float v1v25Upper;
    float v1v25Lower;
    float v1v8Upper;
    float v1v8Lower;
    float v3v3Upper;
    float v3v3Lower;
    float v5vanUpper;
    float v5vanLower;
    float v2v5Upper;
    float v2v5Lower;
    float v1vrtUpper;
    float v1vrtLower;
    float v1v8rtUpper;
    float v1v8rtLower;
};

class Input_Data : public Test_Base
{
public:

    Input_Data() :
        Test_Base(Test_Base::TestTypeEnum::Test_Input)
    {

    }

    int numberOfChannels;
    int uperLimitNonAct;
    int lowerLimitNonAct;
    int uperLimitAct;
    int lowerLimitAct;
    long uperLimitAnalogFreq;
    long lowerLimitAnalogFreq;
    long uperLimitDigitalFreq160k;
    long lowerLimitDigitalFreq160k;
    long uperLimitDigitalFreq300k;
    long lowerLimitDigitalFreq300k;
    long uperLimitDigitalFreq15k;
    long lowerLimitDigitalFreq15k;
    QString measureType;
    QString pullUpDn;
};

class Sensor_Data : public Test_Base
{
public:

    Sensor_Data() :
        Test_Base(Test_Base::TestTypeEnum::Test_Sensor)
    {

    }

    QString testType;
    QString signalType;
    QString phonic;
    QString phase;
    QString dcLevel;
    QString peripheral;

    float uperPositivePressure;
    float lowerPositivePressure;
    float uperNegativePressure;
    float lowerNegativePressure;

    float uperPoorLambda;
    float lowerPoorLambda;
    float uperStoichiometryLambda;
    float lowerStoichiometryLambda;
    float uperRichLambda;
    float lowerRichLambda;

    int numberOfChannels;

    int lowerExtraLowRpmLimit;
    int uperExtraLowRpmLimit;
    int lowerLowRpmLimit;
    int uperLowRpmLimit;
    int lowerHighRpmLimit;
    int uperHighRpmLimit;

};

class Interface_Data : public Test_Base
{
public:

    Interface_Data() :
        Test_Base(Test_Base::TestTypeEnum::Test_Interface)
    {

    }

//    QString startTest;
    float latitude;
    float longitude;
    float radius;
    float x_axisMax;
    float x_axisMin;
    float y_axisMax;
    float y_axisMin;
    float z_axisMax;
    float z_axisMin;


    QString ssid;
    QString password;

    int numberOfChannels;
};
#endif // ITEST_H
