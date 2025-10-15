#ifndef XMLREADER_H
#define XMLREADER_H

#include "FT_Prot_V2/FT_Prot_V2_Comm.h"
#include "ITest.h"
#include "Processes/Process_Controller.h"
#include <QObject>
#include <QXmlStreamReader>
#include <QFile>
#include <QDebug>
#include "TestResult.h"
#include "TestResult_Controller.h"
#include "Network/SerialCommunication.h"

typedef struct
{
    QString startElementName;
    QString endElementName;
    QString attributeName;
    QString attributeValue;
    QString text;
}XmlData;

class XMLReader : public QObject
{
    Q_OBJECT
public:
    explicit XMLReader(QObject *parent = nullptr);

    bool loadXMLFile                            (const QString &filePath, QVector<Test_Base*>& testList, QVector<FT_Prot_V2_Comm*> protocolTesterVec, FT_Prot_V2_Comm* protocolECU, Process_Controller* processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, SerialCommunication *serialCommunication, QString lote, QString serie, QString testerId);

    void xmlInternalSourcesVPWRTag              (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSourcesVPITag               (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSourcesSensors5VTag         (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSourcesInterface3v8Tag      (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSourcesVCCTag               (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSourcesVBoostTag            (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSources1V25Tag              (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSources1V8Tag               (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSources3V3Tag               (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSources5VANTag              (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSources2V5Tag               (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSources1V0RTTag             (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInternalSources1V8RTTag             (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInjectionActTag                     (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInjectionCapacitiveLoadTag          (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlInjectionInductiveLoadTag           (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlIgnitionActTag                      (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlIgnitionCapacitiveLoadTag           (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlIgnitionInductiveLoadTag            (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlIgnitionCurrentPullUpTag            (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlHBridgeActTag                       (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlHBridgePresetCurrentTag             (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlHBridgeTriStateDiodeTag             (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlAnalogOutputVoltageValidationTag    (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlAnalogOutputResponseTimeTag         (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlRPMHallTag                          (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlRPMInductiveSingleTag               (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlRPMInductiveDifferentialTag         (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlPhaseHallTag                        (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlPhaseInductiveSingleTag             (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlPhaseInductiveDifferentialTag       (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlVRBiasTag                           (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlVRInductiveSingleTag                (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlVRInductiveDifferentialTag          (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlGearControllerTag                   (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlMapSensorTag                        (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlWidebandSensorTag                   (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlAccelerometerGyroscopeSensorTag     (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, SerialCommunication *serialCommunication, QString lote, QString serie, QString testerId);

    void xmlGeneralVerificationTag              (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlAnalogFrequencyTag                  (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlDigitalFrequencyTag                 (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlFixedPullUpTag                      (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlSelectablePullUpTag                 (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlIhmTestTag                          (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlAudioInTestTag                      (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlAudioOutTestTag                     (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlMemoryTestTag                       (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlGPSTestTag                          (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlWiFiTestTag                         (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);

    void xmlCanTestTag                          (QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId);


    QVector<Test_Base*> getTests();

    QVector<XmlData> getXMLData() const;

private:
    QFile m_file;

    QVector<XmlData> m_xmlData;

signals:
    void sendMessageToTextBox(QString message);
    void testStateUpdate(Test_Base::TestStateEnum testState, QString groupName, QString name);
    void channelListUpdate(QString channel, QString groupName, QString name, QString errorDescription);
    void cancelButtonClicked();
    void setSecondProgressBarValue(float value);
    void setCancelButtonEnable(bool enable);
    void setCancelButtonOpacity(float opacity);
//    QStringList m_namesList;
};

#endif // XMLREADER_H
