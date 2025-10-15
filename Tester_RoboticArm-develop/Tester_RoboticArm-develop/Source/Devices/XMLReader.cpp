#include "XMLReader.h"
#include "Tests/FTAnalogOutputVerify/Test_FTAnalogOutputVerify_ResponseTime.h"
#include "Tests/FTAnalogOutputVerify/Test_FTAnalogOutputVerify_ValidationVoltage.h"
#include "Tests/FTCommunicationVerify/Test_FTCommunicationVerify_AudioInTest.h"
#include "Tests/FTCommunicationVerify/Test_FTCommunicationVerify_AudioOutTest.h"
#include "Tests/FTCommunicationVerify/Test_FTCommunicationVerify_CanCommunication.h"
#include "Tests/FTCommunicationVerify/Test_FTCommunicationVerify_GPSTest.h"
#include "Tests/FTCommunicationVerify/Test_FTCommunicationVerify_MemoryVerify.h"
#include "Tests/FTCommunicationVerify/Test_FTCommunicationVerify_WifiTest.h"
#include "Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_Act.h"
#include "Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_PreSetCurrent.h"
#include "Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_TriStateDiode.h"
#include "Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_Act.h"
#include "Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_CapacitiveLoad.h"
#include "Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_CurrentPullUp.h"
#include "Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_InductiveLoad.h"
#include "Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_Act.h"
#include "Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_CapacitiveLoad.h"
#include "Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_InductiveLoad.h"
#include "Tests/FTIhmVerify/Test_FTIhmVerify.h"
#include "Tests/FTInputVerify/Test_FTInputVerify_AnalogFrequencyTest.h"
#include "Tests/FTInputVerify/Test_FTInputVerify_DigitalFrequencyTest.h"
#include "Tests/FTInputVerify/Test_FTInputVerify_FixedPullUpTest.h"
#include "Tests/FTInputVerify/Test_FTInputVerify_SelectablePullUpTest.h"
#include "Tests/FTInputVerify/Test_FTInputVerify_ShortVerify.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_AccelerometerGyroscope.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_MAP.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMHall.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMInductiveSingle.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMInductiveDifferential.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseHall.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseInductiveSingle.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseInductiveDifferential.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRBias.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRSingle.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRDifferential.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_GearController.h"
#include "Tests/FTSensorInputVerify/Test_FTSensorInputVerify_WidebandSensor.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V0RT.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V25.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V8.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V8RT.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_2V5.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_3V3.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_5VAN.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_Interface3V8.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_Sensors5V.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VBOOST.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VCC.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VPI.h"
#include "Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VPWR.h"
#include "qglobal.h"
#include "TestResult_Controller.h"

XMLReader::XMLReader(QObject *parent)
    : QObject{parent}
{
}

bool XMLReader::loadXMLFile(const QString &filePath,
                            QVector<Test_Base*>& testList,
                            QVector<FT_Prot_V2_Comm*> protocolTesterVec,
                            FT_Prot_V2_Comm* protocolECU,
                            Process_Controller* processCtrl,
                            FT_Prot_V2_Comm::FT_Prot_V2_DevData* ProtDataTester,
                            FT_Prot_V2_Comm::FT_Prot_V2_DevData* protDataECU,
                            QVector<TestResult*>& testResult,
                            TestResult_Controller* testResultController,
                            SerialCommunication *serialCommunication,
                            QString lote,
                            QString serie,
                            QString testerId)
{
    QXmlStreamReader xml;

    bool tester = false;
    bool test = false;
    bool internalSources = false;
    bool outputs = false;
    bool inputs = false;
    bool interface = false;
    bool sensorInput = false;
    bool whiteInputs = false;
    bool injection = false;
    bool ignition = false;
    bool hbridge = false;
    bool analogOutput = false;    
    bool rpm = false;
    bool phase = false;
    bool vr = false;
    bool gear = false;
    bool map = false;
    bool wideband = false;
    bool acceleGyro = false;
    bool ihm = false;
    bool communication = false;


    m_file.setFileName(filePath);    

    if (!m_file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open file:" << filePath;
        return false;
    }

    xml.setDevice(&m_file);

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
//            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
//                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "tester")
            {
                tester = true;                
            }
            else if(data.startElementName == "test" && tester)
            {
                test = true;
            }
            else if(data.startElementName == "internalSources" && test)
            {
                internalSources = true;
            }
            else if(data.startElementName == "outputs" && test)
            {
                outputs = true;
            }
            else if(data.startElementName == "inputs" && test)
            {
                inputs = true;
            }
            else if(data.startElementName == "interface" && test)
            {
                interface = true;
            }
            else if(data.startElementName == "sensorInput" && inputs)
            {
                sensorInput = true;
            }
            else if(data.startElementName == "whiteInputs" && inputs)
            {
                whiteInputs = true;
            }
            else if(data.startElementName == "injection" && outputs)
            {
                injection = true;
                ignition = false;
                hbridge = false;
                analogOutput = false;
            }
            else if (data.startElementName == "ignition" && outputs)
            {                
                ignition = true;
                injection = false;
                hbridge = false;
                analogOutput = false;
            }
            else if (data.startElementName == "hbridge" && outputs)
            {                
                hbridge = true;
                ignition = false;
                injection = false;
                analogOutput = false;
            }            
            else if (data.startElementName == "analogOutput" && outputs)
            {
                analogOutput = true;
                hbridge = true;
                ignition = false;
                injection = false;                
            }
            else if(data.startElementName == "rpm" && sensorInput)
            {
                rpm = true;
                phase = false;
                vr = false;
                gear = false;
                map = false;
                wideband = false;
                acceleGyro = false;
            }
            else if(data.startElementName == "phase" && sensorInput)
            {
                phase = true;
                rpm = false;
                vr = false;
                gear = false;
                map = false;
                wideband = false;
                acceleGyro = false;
            }
            else if(data.startElementName == "vr" && sensorInput)
            {
                vr = true;
                rpm = false;
                phase = false;
                gear = false;
                map = false;
                wideband = false;
                acceleGyro = false;
            }
            else if(data.startElementName == "gearController" && sensorInput)
            {
                gear = true;
                rpm = false;
                phase = false;
                vr = false;
                map = false;
                wideband = false;
                acceleGyro = false;
            }
            else if(data.startElementName == "mapSensor" && sensorInput)
            {
                map = true;
                gear = false;
                rpm = false;
                phase = false;
                vr = false;
                wideband = false;
                acceleGyro = false;
            }
            else if(data.startElementName == "widebandSensor" && sensorInput)
            {
                wideband = true;
                gear = false;
                rpm = false;
                phase = false;
                vr = false;
                map = false;
                acceleGyro = false;
            }
            else if(data.startElementName == "acceleGyroSensor" && sensorInput)
            {
                acceleGyro = true;
                wideband = false;
                gear = false;
                rpm = false;
                phase = false;
                vr = false;
                map = false;
            }
            else if(data.startElementName == "ihm" && interface)
            {
                ihm = true;
            }
            else if(data.startElementName == "communication" && interface)
            {
                communication = true;
            }
            else if(data.startElementName == "vpwr" && internalSources)
            {
                xmlInternalSourcesVPWRTag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "vpi" && internalSources)
            {
                xmlInternalSourcesVPITag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "sensors5V" && internalSources)
            {
                xmlInternalSourcesSensors5VTag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "interface3v8" && internalSources)
            {
                xmlInternalSourcesInterface3v8Tag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "vcc" && internalSources)
            {
                xmlInternalSourcesVCCTag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "vboost" && internalSources)
            {
                xmlInternalSourcesVBoostTag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "v1v25" && internalSources)
            {
                xmlInternalSources1V25Tag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "v1v8" && internalSources)
            {
                xmlInternalSources1V8Tag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "v3v3" && internalSources)
            {
                xmlInternalSources3V3Tag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "v5van" && internalSources)
            {
                xmlInternalSources5VANTag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "v2v5" && internalSources)
            {
                xmlInternalSources2V5Tag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "v1v0rt" && internalSources)
            {
                xmlInternalSources1V0RTTag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "v1v8rt" && internalSources)
            {
                xmlInternalSources1V8RTTag(xml, testList, protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "act" && injection)
            {
                xmlInjectionActTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if (data.startElementName == "capacitiveLoad" && injection)
            {
                xmlInjectionCapacitiveLoadTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "inductiveLoad" && injection)
            {
                xmlInjectionInductiveLoadTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "act" && ignition)
            {
                xmlIgnitionActTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if (data.startElementName == "capacitiveLoad" && ignition)
            {
                xmlIgnitionCapacitiveLoadTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if (data.startElementName == "inductiveLoad" && ignition)
            {
                xmlIgnitionInductiveLoadTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "currentPullup" && ignition)
            {
                xmlIgnitionCurrentPullUpTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "act" && hbridge)
            {
                xmlHBridgeActTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "preSetCurrent" && hbridge)
            {
                xmlHBridgePresetCurrentTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "triStateDiode" && hbridge)
            {
                xmlHBridgeTriStateDiodeTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "validationVoltage" && analogOutput)
            {
                xmlAnalogOutputVoltageValidationTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }            
            else if(data.startElementName == "responseTime" && analogOutput)
            {
                xmlAnalogOutputResponseTimeTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "hall" && rpm)
            {
                xmlRPMHallTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "inductiveSingle" && rpm)
            {
                xmlRPMInductiveSingleTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "inductiveDifferential" && rpm)
            {
                xmlRPMInductiveDifferentialTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "hall" && phase)
            {
                xmlPhaseHallTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "inductiveSingle" && phase)
            {
                xmlPhaseInductiveSingleTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "inductiveDifferential" && phase)
            {
                xmlPhaseInductiveDifferentialTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "bias" && vr)
            {
                xmlVRBiasTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "inductiveSingle" && vr)
            {
                xmlVRInductiveSingleTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "inductiveDifferential" && vr)
            {
                xmlVRInductiveDifferentialTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "gear" && gear)
            {
                xmlGearControllerTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "map" && map)
            {
                xmlMapSensorTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "wideband" && wideband)
            {
                xmlWidebandSensorTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "acceleGyro" && acceleGyro)
            {
                xmlAccelerometerGyroscopeSensorTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, serialCommunication, lote, serie, testerId);
            }
            else if(data.startElementName == "generalVerification" && whiteInputs)
            {
                xmlGeneralVerificationTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "analogFrequency" && whiteInputs)
            {
                xmlAnalogFrequencyTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "digitalFrequency" && whiteInputs)
            {
                xmlDigitalFrequencyTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "fixedPullUp" && whiteInputs)
            {
                xmlFixedPullUpTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "selectablePullUp" && whiteInputs)
            {
                xmlSelectablePullUpTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "ihmTest" && ihm)
            {
                xmlIhmTestTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "audioInTest" && ihm)
            {
                xmlAudioInTestTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "audioOutTest" && ihm)
            {
                xmlAudioOutTestTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "memoryTest" && communication)
            {
                xmlMemoryTestTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "gpsTest" && communication)
            {
                xmlGPSTestTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "wifiTest" && communication)
            {
                xmlWiFiTestTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else if(data.startElementName == "canTest" && communication)
            {
                xmlCanTestTag(xml, testList, protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, lote, serie, testerId);
            }
            else
            {
                return false;
                break;
            }
            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
//            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);
//            qDebug() << "Fim do elemento:" << elementName;
        }
    }

    if (xml.hasError())
    {
        qDebug() << "XML error:" << xml.errorString();
        return false;
    }

    m_file.close();
    return true;
    //    return true;
}

void XMLReader::xmlInternalSourcesVPWRTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_VPWR* _internalSourceVPWRTest = new Test_FTInternalSourceVerify_VPWR(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
//            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
//                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPWRTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPWRTest->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPWRTest->errorDescription = data.text;
            }

            else if (data.startElementName == "pvpwrUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPWRTest->pvpwrUpper = data.text.toFloat();
            }

            else if (data.startElementName == "pvpwrLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPWRTest->pvpwrLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
//            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "vpwr")
            {
                _internalSourceVPWRTest->lote = lote;
                _internalSourceVPWRTest->serie = serie;
                _internalSourceVPWRTest->testerId = testerId;
                connect(_internalSourceVPWRTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSourceVPWRTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSourceVPWRTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSourceVPWRTest, &Test_FTInternalSourceVerify_VPWR::slot_CancelButtonClicked);
                testList.append(_internalSourceVPWRTest);
                _ok = true;
                break;
            }
//            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSourceVPWRTest;
    }
}

void XMLReader::xmlInternalSourcesVPITag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_VPI* _internalSourceVPITest = new Test_FTInternalSourceVerify_VPI(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPITest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPITest->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPITest->errorDescription = data.text;
            }

            else if (data.startElementName == "vpiUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPITest->vpiUpper = data.text.toFloat();
            }

            else if (data.startElementName == "vpiLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVPITest->vpiLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "vpi")
            {
                _internalSourceVPITest->lote = lote;
                _internalSourceVPITest->serie = serie;
                _internalSourceVPITest->testerId = testerId;
                connect(_internalSourceVPITest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSourceVPITest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSourceVPITest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSourceVPITest, &Test_FTInternalSourceVerify_VPI::slot_CancelButtonClicked);
                testList.append(_internalSourceVPITest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSourceVPITest;
    }
}

void XMLReader::xmlInternalSourcesSensors5VTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_Sensors5V* _internalSourceSensor5VTest = new Test_FTInternalSourceVerify_Sensors5V(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceSensor5VTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceSensor5VTest->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceSensor5VTest->errorDescription = data.text;
            }

            else if (data.startElementName == "v5vsensorsUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceSensor5VTest->v5vsensorsUpper = data.text.toFloat();
            }

            else if (data.startElementName == "v5vsensorsLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceSensor5VTest->v5vsensorsLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "sensors5V")
            {
                _internalSourceSensor5VTest->lote = lote;
                _internalSourceSensor5VTest->serie = serie;
                _internalSourceSensor5VTest->testerId = testerId;
                connect(_internalSourceSensor5VTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSourceSensor5VTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSourceSensor5VTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSourceSensor5VTest, &Test_FTInternalSourceVerify_Sensors5V::slot_CancelButtonClicked);
                testList.append(_internalSourceSensor5VTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSourceSensor5VTest;
    }
}

void XMLReader::xmlInternalSourcesInterface3v8Tag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_Interface3V8* _internalSourceInterface3V8Test = new Test_FTInternalSourceVerify_Interface3V8(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceInterface3V8Test->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceInterface3V8Test->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceInterface3V8Test->errorDescription = data.text;
            }

            else if (data.startElementName == "v3v8interfaceUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceInterface3V8Test->v3v8interfaceUpper = data.text.toFloat();
            }

            else if (data.startElementName == "v3v8interfaceLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceInterface3V8Test->v3v8interfaceLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "interface3v8")
            {
                _internalSourceInterface3V8Test->lote = lote;
                _internalSourceInterface3V8Test->serie = serie;
                _internalSourceInterface3V8Test->testerId = testerId;
                connect(_internalSourceInterface3V8Test, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSourceInterface3V8Test, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSourceInterface3V8Test, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSourceInterface3V8Test, &Test_FTInternalSourceVerify_Interface3V8::slot_CancelButtonClicked);
                testList.append(_internalSourceInterface3V8Test);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSourceInterface3V8Test;
    }
}

void XMLReader::xmlInternalSourcesVCCTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_VCC* _internalSourceVCCTest = new Test_FTInternalSourceVerify_VCC(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVCCTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVCCTest->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVCCTest->errorDescription = data.text;
            }

            else if (data.startElementName == "vccUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVCCTest->vccUpper = data.text.toFloat();
            }

            else if (data.startElementName == "vccLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVCCTest->vccLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "vcc")
            {
                _internalSourceVCCTest->lote = lote;
                _internalSourceVCCTest->serie = serie;
                _internalSourceVCCTest->testerId = testerId;
                connect(_internalSourceVCCTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSourceVCCTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSourceVCCTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSourceVCCTest, &Test_FTInternalSourceVerify_VCC::slot_CancelButtonClicked);
                testList.append(_internalSourceVCCTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSourceVCCTest;
    }
}

void XMLReader::xmlInternalSourcesVBoostTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_VBOOST* _internalSourceVBoostTest = new Test_FTInternalSourceVerify_VBOOST(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVBoostTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVBoostTest->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVBoostTest->errorDescription = data.text;
            }

            else if (data.startElementName == "vboostUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVBoostTest->vboostUpper = data.text.toFloat();
            }

            else if (data.startElementName == "vboostLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSourceVBoostTest->vboostLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "vboost")
            {
                _internalSourceVBoostTest->lote = lote;
                _internalSourceVBoostTest->serie = serie;
                _internalSourceVBoostTest->testerId = testerId;
                connect(_internalSourceVBoostTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSourceVBoostTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSourceVBoostTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSourceVBoostTest, &Test_FTInternalSourceVerify_VBOOST::slot_CancelButtonClicked);
                testList.append(_internalSourceVBoostTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSourceVBoostTest;
    }
}

void XMLReader::xmlInternalSources1V25Tag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_1V25* _internalSource1V25Test = new Test_FTInternalSourceVerify_1V25(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V25Test->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V25Test->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V25Test->errorDescription = data.text;
            }

            else if (data.startElementName == "v1v25Upper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V25Test->v1v25Upper = data.text.toFloat();
            }

            else if (data.startElementName == "v1v25Lower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V25Test->v1v25Lower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "v1v25")
            {
                _internalSource1V25Test->lote = lote;
                _internalSource1V25Test->serie = serie;
                _internalSource1V25Test->testerId = testerId;
                connect(_internalSource1V25Test, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSource1V25Test, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSource1V25Test, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSource1V25Test, &Test_FTInternalSourceVerify_1V25::slot_CancelButtonClicked);
                testList.append(_internalSource1V25Test);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSource1V25Test;
    }
}

void XMLReader::xmlInternalSources1V8Tag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_1V8* _internalSource1V8Test = new Test_FTInternalSourceVerify_1V8(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8Test->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8Test->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8Test->errorDescription = data.text;
            }

            else if (data.startElementName == "v1v8Upper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8Test->v1v8Upper = data.text.toFloat();
            }

            else if (data.startElementName == "v1v8Lower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8Test->v1v8Lower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "v1v8")
            {
                _internalSource1V8Test->lote = lote;
                _internalSource1V8Test->serie = serie;
                _internalSource1V8Test->testerId = testerId;
                connect(_internalSource1V8Test, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSource1V8Test, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSource1V8Test, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSource1V8Test, &Test_FTInternalSourceVerify_1V8::slot_CancelButtonClicked);
                testList.append(_internalSource1V8Test);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSource1V8Test;
    }
}

void XMLReader::xmlInternalSources3V3Tag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_3V3* _internalSource3V3Test = new Test_FTInternalSourceVerify_3V3(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource3V3Test->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource3V3Test->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource3V3Test->errorDescription = data.text;
            }

            else if (data.startElementName == "v3v3Upper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource3V3Test->v3v3Upper = data.text.toFloat();
            }

            else if (data.startElementName == "v3v3Lower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource3V3Test->v3v3Lower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "v3v3")
            {
                _internalSource3V3Test->lote = lote;
                _internalSource3V3Test->serie = serie;
                _internalSource3V3Test->testerId = testerId;
                connect(_internalSource3V3Test, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSource3V3Test, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSource3V3Test, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSource3V3Test, &Test_FTInternalSourceVerify_3V3::slot_CancelButtonClicked);
                testList.append(_internalSource3V3Test);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSource3V3Test;
    }
}

void XMLReader::xmlInternalSources5VANTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_5VAN* _internalSource5VANTest = new Test_FTInternalSourceVerify_5VAN(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource5VANTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource5VANTest->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource5VANTest->errorDescription = data.text;
            }

            else if (data.startElementName == "v5vanUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource5VANTest->v5vanUpper = data.text.toFloat();
            }

            else if (data.startElementName == "v5vanLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource5VANTest->v5vanLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "v5van")
            {
                _internalSource5VANTest->lote = lote;
                _internalSource5VANTest->serie = serie;
                _internalSource5VANTest->testerId = testerId;
                connect(_internalSource5VANTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSource5VANTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSource5VANTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSource5VANTest, &Test_FTInternalSourceVerify_5VAN::slot_CancelButtonClicked);
                testList.append(_internalSource5VANTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSource5VANTest;
    }
}

void XMLReader::xmlInternalSources2V5Tag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_2V5* _internalSource2V5Test = new Test_FTInternalSourceVerify_2V5(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource2V5Test->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource2V5Test->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource2V5Test->errorDescription = data.text;
            }

            else if (data.startElementName == "v2v5Upper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource2V5Test->v2v5Upper = data.text.toFloat();
            }

            else if (data.startElementName == "v2v5Lower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource2V5Test->v2v5Lower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "v2v5")
            {
                _internalSource2V5Test->lote = lote;
                _internalSource2V5Test->serie = serie;
                _internalSource2V5Test->testerId = testerId;
                connect(_internalSource2V5Test, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSource2V5Test, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSource2V5Test, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSource2V5Test, &Test_FTInternalSourceVerify_2V5::slot_CancelButtonClicked);
                testList.append(_internalSource2V5Test);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSource2V5Test;
    }
}

void XMLReader::xmlInternalSources1V0RTTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_1V0RT* _internalSource1V0RTTest = new Test_FTInternalSourceVerify_1V0RT(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V0RTTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V0RTTest->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V0RTTest->errorDescription = data.text;
            }

            else if (data.startElementName == "v1vrtUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V0RTTest->v1vrtUpper = data.text.toFloat();
            }

            else if (data.startElementName == "v1vrtLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V0RTTest->v1vrtLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "v1v0rt")
            {
                _internalSource1V0RTTest->lote = lote;
                _internalSource1V0RTTest->serie = serie;
                _internalSource1V0RTTest->testerId = testerId;
                connect(_internalSource1V0RTTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSource1V0RTTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSource1V0RTTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSource1V0RTTest, &Test_FTInternalSourceVerify_1V0RT::slot_CancelButtonClicked);
                testList.append(_internalSource1V0RTTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSource1V0RTTest;
    }
}

void XMLReader::xmlInternalSources1V8RTTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInternalSourceVerify_1V8RT* _internalSource1V8RTTest = new Test_FTInternalSourceVerify_1V8RT(protocolTesterVec, processCtrl, ProtDataTester, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8RTTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8RTTest->name = data.text;
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8RTTest->errorDescription = data.text;
            }

            else if (data.startElementName == "v1v8rtUpper")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8RTTest->v1v8rtUpper = data.text.toFloat();
            }

            else if (data.startElementName == "v1v8rtLower")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _internalSource1V8RTTest->v1v8rtLower = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "v1v8rt")
            {
                _internalSource1V8RTTest->lote = lote;
                _internalSource1V8RTTest->serie = serie;
                _internalSource1V8RTTest->testerId = testerId;
                connect(_internalSource1V8RTTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_internalSource1V8RTTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_internalSource1V8RTTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _internalSource1V8RTTest, &Test_FTInternalSourceVerify_1V8RT::slot_CancelButtonClicked);
                testList.append(_internalSource1V8RTTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _internalSource1V8RTTest;
    }
}

void XMLReader::xmlInjectionActTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_Injection_Act* _injectionActTest = new Test_FTDigitalOutputVerify_Injection_Act(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
//            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
//                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->uperLimitNonAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->lowerLimitNonAct = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionActTest->errorDescription = data.text;
            }
            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
//            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "act")
            {
                _injectionActTest->lote = lote;
                _injectionActTest->serie = serie;
                _injectionActTest->testerId = testerId;
                connect(_injectionActTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_injectionActTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_injectionActTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _injectionActTest, &Test_FTDigitalOutputVerify_Injection_Act::slot_CancelButtonClicked);
                testList.append(_injectionActTest);
                _ok = true;
                break;
            }
//            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _injectionActTest;
    }
}

void XMLReader::xmlInjectionCapacitiveLoadTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_Injection_CapacitiveLoad* _injectionCapacitiveLoadTest = new Test_FTDigitalOutputVerify_Injection_CapacitiveLoad(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
//            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
//                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->lowerLimitAct = data.text.toInt();
            }
            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionCapacitiveLoadTest->errorDescription = data.text;
            }
            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
//            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "capacitiveLoad")
            {
                _injectionCapacitiveLoadTest->lote = lote;
                _injectionCapacitiveLoadTest->serie = serie;
                _injectionCapacitiveLoadTest->testerId = testerId;
                connect(_injectionCapacitiveLoadTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_injectionCapacitiveLoadTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_injectionCapacitiveLoadTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _injectionCapacitiveLoadTest, &Test_FTDigitalOutputVerify_Injection_CapacitiveLoad::slot_CancelButtonClicked);
                testList.append(_injectionCapacitiveLoadTest);
                _ok = true;
                break;
            }
//            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _injectionCapacitiveLoadTest;
    }
}

void XMLReader::xmlInjectionInductiveLoadTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_Injection_InductiveLoad* _injectionInductiveLoadTest = new Test_FTDigitalOutputVerify_Injection_InductiveLoad(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
//            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
//                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->lowerLimitAct = data.text.toInt();
            }
            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _injectionInductiveLoadTest->errorDescription = data.text;
            }
            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "inductiveLoad")
            {
                _injectionInductiveLoadTest->lote = lote;
                _injectionInductiveLoadTest->serie = serie;
                _injectionInductiveLoadTest->testerId = testerId;
                connect(_injectionInductiveLoadTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_injectionInductiveLoadTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_injectionInductiveLoadTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _injectionInductiveLoadTest, &Test_FTDigitalOutputVerify_Injection_InductiveLoad::slot_CancelButtonClicked);
                testList.append(_injectionInductiveLoadTest);
                _ok = true;
                break;
            }
//            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _injectionInductiveLoadTest;
    }
}

void XMLReader::xmlIgnitionActTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_Ignition_Act* _ignitionActTest = new Test_FTDigitalOutputVerify_Ignition_Act(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->uperLimitNonAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->lowerLimitNonAct = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionActTest->errorDescription = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "act")
            {
                _ignitionActTest->lote = lote;
                _ignitionActTest->serie = serie;
                _ignitionActTest->testerId = testerId;
                connect(_ignitionActTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_ignitionActTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_ignitionActTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _ignitionActTest, &Test_FTDigitalOutputVerify_Ignition_Act::slot_CancelButtonClicked);
                testList.append(_ignitionActTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _ignitionActTest;
    }
}

void XMLReader::xmlIgnitionCapacitiveLoadTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_Ignition_CapacitiveLoad* _ignitionCapacitiveLoadTest = new Test_FTDigitalOutputVerify_Ignition_CapacitiveLoad(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->lowerLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCapacitiveLoadTest->errorDescription = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "capacitiveLoad")
            {
                _ignitionCapacitiveLoadTest->lote = lote;
                _ignitionCapacitiveLoadTest->serie = serie;
                _ignitionCapacitiveLoadTest->testerId = testerId;
                connect(_ignitionCapacitiveLoadTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_ignitionCapacitiveLoadTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_ignitionCapacitiveLoadTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _ignitionCapacitiveLoadTest, &Test_FTDigitalOutputVerify_Ignition_CapacitiveLoad::slot_CancelButtonClicked);
                testList.append(_ignitionCapacitiveLoadTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _ignitionCapacitiveLoadTest;
    }
}

void XMLReader::xmlIgnitionInductiveLoadTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_Ignition_InductiveLoad* _ignitionInductiveLoadTest = new Test_FTDigitalOutputVerify_Ignition_InductiveLoad(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->lowerLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionInductiveLoadTest->errorDescription = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "inductiveLoad")
            {
                _ignitionInductiveLoadTest->lote = lote;
                _ignitionInductiveLoadTest->serie = serie;
                _ignitionInductiveLoadTest->testerId = testerId;
                connect(_ignitionInductiveLoadTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_ignitionInductiveLoadTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_ignitionInductiveLoadTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _ignitionInductiveLoadTest, &Test_FTDigitalOutputVerify_Ignition_InductiveLoad::slot_CancelButtonClicked);
                testList.append(_ignitionInductiveLoadTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _ignitionInductiveLoadTest;
    }
}

void XMLReader::xmlIgnitionCurrentPullUpTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_Ignition_CurrentPullUp* _ignitionCurrentPullupTest = new Test_FTDigitalOutputVerify_Ignition_CurrentPullUp(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->uperLimitNonAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->lowerLimitNonAct = data.text.toInt();
            }

            else if (data.startElementName == "errorDescription")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ignitionCurrentPullupTest->errorDescription = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "currentPullup")
            {
                _ignitionCurrentPullupTest->lote = lote;
                _ignitionCurrentPullupTest->serie = serie;
                _ignitionCurrentPullupTest->testerId = testerId;
                connect(_ignitionCurrentPullupTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_ignitionCurrentPullupTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_ignitionCurrentPullupTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _ignitionCurrentPullupTest, &Test_FTDigitalOutputVerify_Ignition_CurrentPullUp::slot_CancelButtonClicked);
                testList.append(_ignitionCurrentPullupTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _ignitionCurrentPullupTest;
    }
}

void XMLReader::xmlHBridgeActTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_HBridge_Act* _hbridgeActTest = new Test_FTDigitalOutputVerify_HBridge_Act(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->lowerLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeActTest->uperLimitNonAct = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "act")
            {
                _hbridgeActTest->lote = lote;
                _hbridgeActTest->serie = serie;
                _hbridgeActTest->testerId = testerId;
                connect(_hbridgeActTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_hbridgeActTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_hbridgeActTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _hbridgeActTest, &Test_FTDigitalOutputVerify_HBridge_Act::slot_CancelButtonClicked);
                testList.append(_hbridgeActTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _hbridgeActTest;
    }
}

void XMLReader::xmlHBridgePresetCurrentTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_HBridge_PreSetCurrent* _hbridgePresetCurrentTest = new Test_FTDigitalOutputVerify_HBridge_PreSetCurrent(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgePresetCurrentTest->uperLimitAct = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "preSetCurrent")
            {
                _hbridgePresetCurrentTest->lote = lote;
                _hbridgePresetCurrentTest->serie = serie;
                _hbridgePresetCurrentTest->testerId = testerId;
                connect(_hbridgePresetCurrentTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_hbridgePresetCurrentTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_hbridgePresetCurrentTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _hbridgePresetCurrentTest, &Test_FTDigitalOutputVerify_HBridge_PreSetCurrent::slot_CancelButtonClicked);
                testList.append(_hbridgePresetCurrentTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _hbridgePresetCurrentTest;
    }
}

void XMLReader::xmlHBridgeTriStateDiodeTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTDigitalOutputVerify_HBridge_TriStateDiode* _hbridgeTristateDiodeTest = new Test_FTDigitalOutputVerify_HBridge_TriStateDiode(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->name = data.text;
            }

            else if (data.startElementName == "outputType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->outputType = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "ECUPullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->ECUPullUpDn = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "loadType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->loadType = data.text;
            }

            else if (data.startElementName == "testerHBState")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->testerHBState = data.text;
            }

            else if (data.startElementName == "PWMFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->PWMFreq = data.text;
            }

            else if (data.startElementName == "PWMDuty")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->PWMDuty = data.text;
            }

            else if (data.startElementName == "individualTest")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->individualTest = data.text;
            }

            else if (data.startElementName == "individualTestChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->individualTestChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _hbridgeTristateDiodeTest->uperLimitAct = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "triStateDiode")
            {
                _hbridgeTristateDiodeTest->lote = lote;
                _hbridgeTristateDiodeTest->serie = serie;
                _hbridgeTristateDiodeTest->testerId = testerId;
                connect(_hbridgeTristateDiodeTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_hbridgeTristateDiodeTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_hbridgeTristateDiodeTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _hbridgeTristateDiodeTest, &Test_FTDigitalOutputVerify_HBridge_TriStateDiode::slot_CancelButtonClicked);
                testList.append(_hbridgeTristateDiodeTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _hbridgeTristateDiodeTest;
    }
}

void XMLReader::xmlAnalogOutputVoltageValidationTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTAnalogOutputVerify_ValidationVoltage* _analogOutputVoltageValidationTest = new Test_FTAnalogOutputVerify_ValidationVoltage(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputVoltageValidationTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputVoltageValidationTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputVoltageValidationTest->testType = data.text;
            }

            else if (data.startElementName == "lastChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputVoltageValidationTest->lastChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputVoltageValidationTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputVoltageValidationTest->lowerLimitAct = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "validationVoltage")
            {
                _analogOutputVoltageValidationTest->lote = lote;
                _analogOutputVoltageValidationTest->serie = serie;
                _analogOutputVoltageValidationTest->testerId = testerId;
                connect(_analogOutputVoltageValidationTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_analogOutputVoltageValidationTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_analogOutputVoltageValidationTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _analogOutputVoltageValidationTest, &Test_FTAnalogOutputVerify_ValidationVoltage::slot_CancelButtonClicked);
                testList.append(_analogOutputVoltageValidationTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _analogOutputVoltageValidationTest;
    }
}

void XMLReader::xmlAnalogOutputResponseTimeTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTAnalogOutputVerify_ResponseTime* _analogOutputResponseTimeTest = new Test_FTAnalogOutputVerify_ResponseTime(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputResponseTimeTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputResponseTimeTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputResponseTimeTest->testType = data.text;
            }

            else if (data.startElementName == "lastChannel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputResponseTimeTest->lastChannel = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputResponseTimeTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogOutputResponseTimeTest->lowerLimitAct = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "responseTime")
            {
                _analogOutputResponseTimeTest->lote = lote;
                _analogOutputResponseTimeTest->serie = serie;
                _analogOutputResponseTimeTest->testerId = testerId;
                connect(_analogOutputResponseTimeTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_analogOutputResponseTimeTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_analogOutputResponseTimeTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _analogOutputResponseTimeTest, &Test_FTAnalogOutputVerify_ResponseTime::slot_CancelButtonClicked);
                testList.append(_analogOutputResponseTimeTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _analogOutputResponseTimeTest;
    }
}

void XMLReader::xmlRPMHallTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_RPMHall* _rpmHallTest = new Test_FTSensorInputVerify_RPMHall(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->testType = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->lowerExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->uperExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "lowerHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->lowerHighRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmHallTest->uperHighRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "hall")
            {
                _rpmHallTest->lote = lote;
                _rpmHallTest->serie = serie;
                _rpmHallTest->testerId = testerId;
                connect(_rpmHallTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_rpmHallTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_rpmHallTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _rpmHallTest, &Test_FTSensorInputVerify_RPMHall::slot_CancelButtonClicked);
                testList.append(_rpmHallTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _rpmHallTest;
    }
}

void XMLReader::xmlRPMInductiveSingleTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_RPMInductiveSingle* _rpmInductiveSingleTest = new Test_FTSensorInputVerify_RPMInductiveSingle(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->testType = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->lowerExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->uperExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "lowerHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->lowerHighRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveSingleTest->uperHighRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "inductiveSingle")
            {
                _rpmInductiveSingleTest->lote = lote;
                _rpmInductiveSingleTest->serie = serie;
                _rpmInductiveSingleTest->testerId = testerId;
                connect(_rpmInductiveSingleTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_rpmInductiveSingleTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_rpmInductiveSingleTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _rpmInductiveSingleTest, &Test_FTSensorInputVerify_RPMInductiveSingle::slot_CancelButtonClicked);
                testList.append(_rpmInductiveSingleTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _rpmInductiveSingleTest;
    }
}

void XMLReader::xmlRPMInductiveDifferentialTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_RPMInductiveDifferential* _rpmInductiveDifferentialTest = new Test_FTSensorInputVerify_RPMInductiveDifferential(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->testType = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->lowerExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->uperExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "lowerHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->lowerHighRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _rpmInductiveDifferentialTest->uperHighRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "inductiveDifferential")
            {
                _rpmInductiveDifferentialTest->lote = lote;
                _rpmInductiveDifferentialTest->serie = serie;
                _rpmInductiveDifferentialTest->testerId = testerId;
                connect(_rpmInductiveDifferentialTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_rpmInductiveDifferentialTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_rpmInductiveDifferentialTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _rpmInductiveDifferentialTest, &Test_FTSensorInputVerify_RPMInductiveDifferential::slot_CancelButtonClicked);
                testList.append(_rpmInductiveDifferentialTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _rpmInductiveDifferentialTest;
    }
}

void XMLReader::xmlPhaseHallTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_PhaseHall* _phaseHallTest = new Test_FTSensorInputVerify_PhaseHall(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->testType = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->lowerExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->uperExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "lowerHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->lowerHighRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseHallTest->uperHighRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "hall")
            {
                _phaseHallTest->lote = lote;
                _phaseHallTest->serie = serie;
                _phaseHallTest->testerId = testerId;
                connect(_phaseHallTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_phaseHallTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_phaseHallTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _phaseHallTest, &Test_FTSensorInputVerify_PhaseHall::slot_CancelButtonClicked);
                testList.append(_phaseHallTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _phaseHallTest;
    }
}

void XMLReader::xmlPhaseInductiveSingleTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_PhaseInductiveSingle* _phaseInductiveSingleTest = new Test_FTSensorInputVerify_PhaseInductiveSingle(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->testType = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->lowerExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->uperExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "lowerHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->lowerHighRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveSingleTest->uperHighRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "inductiveSingle")
            {
                _phaseInductiveSingleTest->lote = lote;
                _phaseInductiveSingleTest->serie = serie;
                _phaseInductiveSingleTest->testerId = testerId;
                connect(_phaseInductiveSingleTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_phaseInductiveSingleTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_phaseInductiveSingleTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _phaseInductiveSingleTest, &Test_FTSensorInputVerify_PhaseInductiveSingle::slot_CancelButtonClicked);
                testList.append(_phaseInductiveSingleTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _phaseInductiveSingleTest;
    }
}

void XMLReader::xmlPhaseInductiveDifferentialTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_PhaseInductiveDifferential* _phaseInductiveDifferentialTest = new Test_FTSensorInputVerify_PhaseInductiveDifferential(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->testType = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->lowerExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->uperExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "lowerHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->lowerHighRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _phaseInductiveDifferentialTest->uperHighRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "inductiveDifferential")
            {
                _phaseInductiveDifferentialTest->lote = lote;
                _phaseInductiveDifferentialTest->serie = serie;
                _phaseInductiveDifferentialTest->testerId = testerId;
                connect(_phaseInductiveDifferentialTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_phaseInductiveDifferentialTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_phaseInductiveDifferentialTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _phaseInductiveDifferentialTest, &Test_FTSensorInputVerify_PhaseInductiveDifferential::slot_CancelButtonClicked);
                testList.append(_phaseInductiveDifferentialTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _phaseInductiveDifferentialTest;
    }
}

void XMLReader::xmlVRBiasTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_VRBias* _vrBiasTest = new Test_FTSensorInputVerify_VRBias(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrBiasTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrBiasTest->name = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrBiasTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrBiasTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrBiasTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrBiasTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrBiasTest->lowerLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrBiasTest->uperLowRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "bias")
            {
                _vrBiasTest->lote = lote;
                _vrBiasTest->serie = serie;
                _vrBiasTest->testerId = testerId;
                connect(_vrBiasTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_vrBiasTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_vrBiasTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _vrBiasTest, &Test_FTSensorInputVerify_VRBias::slot_CancelButtonClicked);
                testList.append(_vrBiasTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _vrBiasTest;
    }
}

void XMLReader::xmlVRInductiveSingleTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_VRSingle* _vrInductiveSingleTest = new Test_FTSensorInputVerify_VRSingle(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->name = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->lowerExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->uperExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "lowerHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->lowerHighRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveSingleTest->uperHighRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "inductiveSingle")
            {
                _vrInductiveSingleTest->lote = lote;
                _vrInductiveSingleTest->serie = serie;
                _vrInductiveSingleTest->testerId = testerId;
                connect(_vrInductiveSingleTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_vrInductiveSingleTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_vrInductiveSingleTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _vrInductiveSingleTest, &Test_FTSensorInputVerify_VRSingle::slot_CancelButtonClicked);
                testList.append(_vrInductiveSingleTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _vrInductiveSingleTest;
    }
}

void XMLReader::xmlVRInductiveDifferentialTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_VRDifferential* _vrInductiveDifferentialTest = new Test_FTSensorInputVerify_VRDifferential(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->testType = data.text;
            }

            else if (data.startElementName == "signalType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->signalType = data.text;
            }

            else if (data.startElementName == "phonic")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->phonic = data.text;
            }

            else if (data.startElementName == "phase")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->phase = data.text;
            }

            else if (data.startElementName == "dcLevel")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->dcLevel = data.text;
            }

            else if(data.startElementName == "lowerExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->lowerExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperExtraLowRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->uperExtraLowRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "lowerHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->lowerHighRpmLimit = data.text.toInt();
            }

            else if(data.startElementName == "uperHighRpmLimit")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _vrInductiveDifferentialTest->uperHighRpmLimit = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "inductiveDifferential")
            {
                _vrInductiveDifferentialTest->lote = lote;
                _vrInductiveDifferentialTest->serie = serie;
                _vrInductiveDifferentialTest->testerId = testerId;
                connect(_vrInductiveDifferentialTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_vrInductiveDifferentialTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_vrInductiveDifferentialTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _vrInductiveDifferentialTest, &Test_FTSensorInputVerify_VRDifferential::slot_CancelButtonClicked);
                testList.append(_vrInductiveDifferentialTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _vrInductiveDifferentialTest;
    }
}

void XMLReader::xmlGearControllerTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_GearController* _gearControllerTest = new Test_FTSensorInputVerify_GearController(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _gearControllerTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _gearControllerTest->name = data.text;
            }

            else if (data.startElementName == "testType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _gearControllerTest->testType = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "gear")
            {
                _gearControllerTest->lote = lote;
                _gearControllerTest->serie = serie;
                _gearControllerTest->testerId = testerId;
                connect(_gearControllerTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_gearControllerTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_gearControllerTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _gearControllerTest, &Test_FTSensorInputVerify_GearController::slot_CancelButtonClicked);
                testList.append(_gearControllerTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _gearControllerTest;
    }
}

void XMLReader::xmlMapSensorTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_MAP* _mapSensorTest = new Test_FTSensorInputVerify_MAP(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _mapSensorTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _mapSensorTest->name = data.text;
            }

            else if (data.startElementName == "peripheral")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _mapSensorTest->peripheral = data.text;
            }

            else if (data.startElementName == "uperPositivePressure")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _mapSensorTest->uperPositivePressure = data.text.toFloat();
            }

            else if (data.startElementName == "lowerPositivePressure")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _mapSensorTest->lowerPositivePressure = data.text.toFloat();
            }

            else if (data.startElementName == "uperNegativePressure")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _mapSensorTest->uperNegativePressure = data.text.toFloat();
            }

            else if (data.startElementName == "lowerNegativePressure")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _mapSensorTest->lowerNegativePressure = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "map")
            {
                _mapSensorTest->lote = lote;
                _mapSensorTest->serie = serie;
                _mapSensorTest->testerId = testerId;
                connect(_mapSensorTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_mapSensorTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_mapSensorTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _mapSensorTest, &Test_FTSensorInputVerify_MAP::slot_CancelButtonClicked);
                testList.append(_mapSensorTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _mapSensorTest;
    }
}

void XMLReader::xmlWidebandSensorTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_WidebandSensor* _widebandSensorTest = new Test_FTSensorInputVerify_WidebandSensor(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->name = data.text;
            }

            else if (data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "uperPoorLambda")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->uperPoorLambda = data.text.toFloat();
            }

            else if (data.startElementName == "lowerPoorLambda")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->lowerPoorLambda = data.text.toFloat();
            }

            else if (data.startElementName == "uperStoichiometryLambda")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->uperStoichiometryLambda = data.text.toFloat();
            }

            else if (data.startElementName == "lowerStoichiometryLambda")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->lowerStoichiometryLambda = data.text.toFloat();
            }

            else if (data.startElementName == "uperRichLambda")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->uperRichLambda = data.text.toFloat();
            }

            else if (data.startElementName == "lowerRichLambda")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _widebandSensorTest->lowerRichLambda = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "wideband")
            {
                _widebandSensorTest->lote = lote;
                _widebandSensorTest->serie = serie;
                _widebandSensorTest->testerId = testerId;
                connect(_widebandSensorTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_widebandSensorTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_widebandSensorTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _widebandSensorTest, &Test_FTSensorInputVerify_WidebandSensor::slot_CancelButtonClicked);
                testList.append(_widebandSensorTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _widebandSensorTest;
    }
}

void XMLReader::xmlAccelerometerGyroscopeSensorTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, SerialCommunication *serialCommunication, QString lote, QString serie, QString testerId)
{
    Test_FTSensorInputVerify_AccelerometerGyroscope* _acceleGyroTest = new Test_FTSensorInputVerify_AccelerometerGyroscope(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController, serialCommunication);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _acceleGyroTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _acceleGyroTest->name = data.text;
            }

            else if (data.startElementName == "xaxismax")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _acceleGyroTest->x_axisMax = data.text.toFloat();
            }

            else if (data.startElementName == "xaxismin")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _acceleGyroTest->x_axisMin = data.text.toFloat();
            }

            else if (data.startElementName == "yaxismax")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _acceleGyroTest->y_axisMax = data.text.toFloat();
            }

            else if (data.startElementName == "yaxismin")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _acceleGyroTest->y_axisMin = data.text.toFloat();
            }

            else if (data.startElementName == "zaxismax")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _acceleGyroTest->z_axisMax = data.text.toFloat();
            }

            else if (data.startElementName == "zaxismin")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _acceleGyroTest->z_axisMin = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "acceleGyro")
            {
                _acceleGyroTest->lote = lote;
                _acceleGyroTest->serie = serie;
                _acceleGyroTest->testerId = testerId;
                connect(_acceleGyroTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_acceleGyroTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_acceleGyroTest, &Test_Base::channelListUpdate, this, &XMLReader::channelListUpdate);
                connect(_acceleGyroTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _acceleGyroTest, &Test_FTSensorInputVerify_AccelerometerGyroscope::slot_CancelButtonClicked);
                connect(_acceleGyroTest, &Test_Base::setCancelButtonEnable, this, &XMLReader::setCancelButtonEnable);
                connect(_acceleGyroTest, &Test_Base::setCancelButtonOpacity, this, &XMLReader::setCancelButtonOpacity);
                testList.append(_acceleGyroTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _acceleGyroTest;
    }
}

void XMLReader::xmlGeneralVerificationTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInputVerify_ShortVerify* _generalVerificationTest = new Test_FTInputVerify_ShortVerify(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _generalVerificationTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _generalVerificationTest->name = data.text;
            }

            else if(data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _generalVerificationTest->numberOfChannels = data.text.toInt();
            }

            else if (data.startElementName == "measureType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _generalVerificationTest->measureType = data.text;
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _generalVerificationTest->pullUpDn = data.text;
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _generalVerificationTest->lowerLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _generalVerificationTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _generalVerificationTest->uperLimitNonAct = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "generalVerification")
            {
                _generalVerificationTest->lote = lote;
                _generalVerificationTest->serie = serie;
                _generalVerificationTest->testerId = testerId;
                connect(_generalVerificationTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_generalVerificationTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_generalVerificationTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _generalVerificationTest, &Test_FTInputVerify_ShortVerify::slot_CancelButtonClicked);
                testList.append(_generalVerificationTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _generalVerificationTest;
    }
}

void XMLReader::xmlAnalogFrequencyTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInputVerify_AnalogFrequencyTest* _analogFrequencyTest = new Test_FTInputVerify_AnalogFrequencyTest(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogFrequencyTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogFrequencyTest->name = data.text;
            }

            else if (data.startElementName == "measureType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogFrequencyTest->measureType = data.text;
            }

            else if (data.startElementName == "lowerLimitAnalogFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogFrequencyTest->lowerLimitAnalogFreq = data.text.toLong();
            }

            else if (data.startElementName == "uperLimitAnalogFreq")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogFrequencyTest->uperLimitAnalogFreq = data.text.toLong();
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _analogFrequencyTest->pullUpDn = data.text;
            }                        

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "analogFrequency")
            {
                _analogFrequencyTest->lote = lote;
                _analogFrequencyTest->serie = serie;
                _analogFrequencyTest->testerId = testerId;
                connect(_analogFrequencyTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_analogFrequencyTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_analogFrequencyTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _analogFrequencyTest, &Test_FTInputVerify_AnalogFrequencyTest::slot_CancelButtonClicked);
                testList.append(_analogFrequencyTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _analogFrequencyTest;
    }
}

void XMLReader::xmlDigitalFrequencyTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInputVerify_DigitalFrequencyTest* _digitalFrequencyTest = new Test_FTInputVerify_DigitalFrequencyTest(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->name = data.text;
            }

            else if (data.startElementName == "measureType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->measureType = data.text;
            }

            else if (data.startElementName == "lowerLimitDigitalFreq160k")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->lowerLimitDigitalFreq160k = data.text.toLong();
            }

            else if (data.startElementName == "uperLimitDigitalFreq160k")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->uperLimitDigitalFreq160k = data.text.toLong();
            }

            else if (data.startElementName == "lowerLimitDigitalFreq300k")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->lowerLimitDigitalFreq300k = data.text.toLong();
            }

            else if (data.startElementName == "uperLimitDigitalFreq300k")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->uperLimitDigitalFreq300k = data.text.toLong();
            }

            else if (data.startElementName == "lowerLimitDigitalFreq15k")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->lowerLimitDigitalFreq15k = data.text.toLong();
            }

            else if (data.startElementName == "uperLimitDigitalFreq15k")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->uperLimitDigitalFreq15k = data.text.toLong();
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _digitalFrequencyTest->pullUpDn = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "digitalFrequency")
            {
                _digitalFrequencyTest->lote = lote;
                _digitalFrequencyTest->serie = serie;
                _digitalFrequencyTest->testerId = testerId;
                connect(_digitalFrequencyTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_digitalFrequencyTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_digitalFrequencyTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _digitalFrequencyTest, &Test_FTInputVerify_DigitalFrequencyTest::slot_CancelButtonClicked);
                testList.append(_digitalFrequencyTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _digitalFrequencyTest;
    }
}

void XMLReader::xmlFixedPullUpTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInputVerify_FixedPullUpTest* _fixedPullUpTest = new Test_FTInputVerify_FixedPullUpTest(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _fixedPullUpTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _fixedPullUpTest->name = data.text;
            }

            else if (data.startElementName == "measureType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _fixedPullUpTest->measureType = data.text;
            }

            else if (data.startElementName == "uperLimitNonAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _fixedPullUpTest->uperLimitNonAct = data.text.toInt();
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _fixedPullUpTest->pullUpDn = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "fixedPullUp")
            {
                _fixedPullUpTest->lote = lote;
                _fixedPullUpTest->serie = serie;
                _fixedPullUpTest->testerId = testerId;
                connect(_fixedPullUpTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_fixedPullUpTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_fixedPullUpTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _fixedPullUpTest, &Test_FTInputVerify_FixedPullUpTest::slot_CancelButtonClicked);
                testList.append(_fixedPullUpTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _fixedPullUpTest;
    }
}

void XMLReader::xmlSelectablePullUpTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTInputVerify_SelectablePullUpTest* _selectablePullUpTest = new Test_FTInputVerify_SelectablePullUpTest(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _selectablePullUpTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _selectablePullUpTest->name = data.text;
            }

            else if (data.startElementName == "measureType")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _selectablePullUpTest->measureType = data.text;
            }

            else if (data.startElementName == "lowerLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _selectablePullUpTest->lowerLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "uperLimitAct")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _selectablePullUpTest->uperLimitAct = data.text.toInt();
            }

            else if (data.startElementName == "pullUpDn")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _selectablePullUpTest->pullUpDn = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "selectablePullUp")
            {
                _selectablePullUpTest->lote = lote;
                _selectablePullUpTest->serie = serie;
                _selectablePullUpTest->testerId = testerId;
                connect(_selectablePullUpTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_selectablePullUpTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_selectablePullUpTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _selectablePullUpTest, &Test_FTInputVerify_SelectablePullUpTest::slot_CancelButtonClicked);
                testList.append(_selectablePullUpTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _selectablePullUpTest;
    }
}

void XMLReader::xmlIhmTestTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTIhmVerify* _ihmVerifyTest = new Test_FTIhmVerify(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ihmVerifyTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _ihmVerifyTest->name = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
//            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "ihmTest")
            {
                _ihmVerifyTest->lote = lote;
                _ihmVerifyTest->serie = serie;
                _ihmVerifyTest->testerId = testerId;
                connect(_ihmVerifyTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_ihmVerifyTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_ihmVerifyTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _ihmVerifyTest, &Test_FTIhmVerify::slot_CancelButtonClicked);
                testList.append(_ihmVerifyTest);
                _ok = true;
                break;
            }
//            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _ihmVerifyTest;
    }
}

void XMLReader::xmlAudioInTestTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTCommunicationVerify_AudioInTest* _audioInTest = new Test_FTCommunicationVerify_AudioInTest(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _audioInTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _audioInTest->name = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "audioInTest")
            {
                _audioInTest->lote = lote;
                _audioInTest->serie = serie;
                _audioInTest->testerId = testerId;
                connect(_audioInTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_audioInTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_audioInTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _audioInTest, &Test_FTCommunicationVerify_AudioInTest::slot_CancelButtonClicked);
                testList.append(_audioInTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _audioInTest;
    }
}

void XMLReader::xmlAudioOutTestTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTCommunicationVerify_AudioOutTest* _audioOutTest = new Test_FTCommunicationVerify_AudioOutTest(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _audioOutTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _audioOutTest->name = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "audioOutTest")
            {
                _audioOutTest->lote = lote;
                _audioOutTest->serie = serie;
                _audioOutTest->testerId = testerId;
                connect(_audioOutTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_audioOutTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_audioOutTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _audioOutTest, &Test_FTCommunicationVerify_AudioOutTest::slot_CancelButtonClicked);
                testList.append(_audioOutTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _audioOutTest;
    }
}

void XMLReader::xmlMemoryTestTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTCommunicationVerify_MemoryVerify* _memoryTest = new Test_FTCommunicationVerify_MemoryVerify(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _memoryTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _memoryTest->name = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "memoryTest")
            {
                _memoryTest->lote = lote;
                _memoryTest->serie = serie;
                _memoryTest->testerId = testerId;
                connect(_memoryTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_memoryTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_memoryTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _memoryTest, &Test_FTCommunicationVerify_MemoryVerify::slot_CancelButtonClicked);
                testList.append(_memoryTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _memoryTest;
    }
}

void XMLReader::xmlGPSTestTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTCommunicationVerify_GPSTest* _gpsTest = new Test_FTCommunicationVerify_GPSTest(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
//            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _gpsTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _gpsTest->name = data.text;
            }

            else if (data.startElementName == "latitude")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _gpsTest->latitude = data.text.toFloat();
            }

            else if (data.startElementName == "longitude")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _gpsTest->latitude = data.text.toFloat();
            }

            else if (data.startElementName == "radius")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _gpsTest->latitude = data.text.toFloat();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "gpsTest")
            {
                _gpsTest->lote = lote;
                _gpsTest->serie = serie;
                _gpsTest->testerId = testerId;
                connect(_gpsTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_gpsTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_gpsTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _gpsTest, &Test_FTCommunicationVerify_GPSTest::slot_CancelButtonClicked);
                testList.append(_gpsTest);
                _ok = true;
                break;
            }
//            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _gpsTest;
    }
}

void XMLReader::xmlWiFiTestTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTCommunicationVerify_WifiTest* _wifiTest = new Test_FTCommunicationVerify_WifiTest(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _wifiTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _wifiTest->name = data.text;
            }

            else if(data.startElementName == "ssid")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _wifiTest->ssid = data.text;
            }

            else if(data.startElementName == "password")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _wifiTest->password = data.text;
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "wifiTest")
            {
                _wifiTest->lote = lote;
                _wifiTest->serie = serie;
                _wifiTest->testerId = testerId;
                connect(_wifiTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_wifiTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_wifiTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _wifiTest, &Test_FTCommunicationVerify_WifiTest::slot_CancelButtonClicked);
                testList.append(_wifiTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _wifiTest;
    }
}

void XMLReader::xmlCanTestTag(QXmlStreamReader &xml, QVector<Test_Base *> &testList, QVector<FT_Prot_V2_Comm *> protocolTesterVec, FT_Prot_V2_Comm *protocolECU, Process_Controller *processCtrl, FT_Prot_V2_Comm::FT_Prot_V2_DevData *ProtDataTester, FT_Prot_V2_Comm::FT_Prot_V2_DevData *protDataECU, QVector<TestResult *> &testResult, TestResult_Controller *testResultController, QString lote, QString serie, QString testerId)
{
    Test_FTCommunicationVerify_CanCommunication* _canTest = new Test_FTCommunicationVerify_CanCommunication(protocolTesterVec, protocolECU, processCtrl, ProtDataTester, protDataECU, testResult, testResultController);
    bool _ok = false;

    while (!xml.atEnd() && !xml.hasError())
    {
        QXmlStreamReader::TokenType token = xml.readNext();

        XmlData data;

        if (token == QXmlStreamReader::StartDocument)
        {
            continue;
        }

        if (token == QXmlStreamReader::StartElement)
        {
            data.startElementName = xml.name().toString();
            //            qDebug() << "Elemento encontrado:" << data.startElementName;

            // Aqui você pode ler os atributos do elemento, se houver
            QXmlStreamAttributes attributes = xml.attributes();
            foreach (const QXmlStreamAttribute& attribute, attributes)
            {
                data.attributeName = attribute.name().toString();
                data.attributeValue = attribute.value().toString();
                //                qDebug() << "Atributo:" << data.attributeName << "=" << data.attributeValue;
            }

            if (data.startElementName == "groupName")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _canTest->groupName = data.text;
            }

            else if (data.startElementName == "name")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _canTest->name = data.text;
            }

            else if(data.startElementName == "numberOfChannels")
            {
                xml.readNext();
                data.text = xml.text().toString();
                m_xmlData.append(data);
                _canTest->numberOfChannels = data.text.toInt();
            }

            m_xmlData.append(data);
        }

        if (token == QXmlStreamReader::Characters && !xml.isWhitespace())
        {
            data.text = xml.text().toString();
            m_xmlData.append(data);
            //            qDebug() << "Texto encontrado:" << data.text;
        }

        if (token == QXmlStreamReader::EndElement)
        {
            data.endElementName = xml.name().toString();
            m_xmlData.append(data);

            if(data.endElementName == "canTest")
            {
                _canTest->lote = lote;
                _canTest->serie = serie;
                _canTest->testerId = testerId;
                connect(_canTest, &Test_Base::sendMessageToTextBox, this, &XMLReader::sendMessageToTextBox);
                connect(_canTest, &Test_Base::testStateUpdate, this, &XMLReader::testStateUpdate);
                connect(_canTest, &Test_Base::setSecondProgressBarValue, this, &XMLReader::setSecondProgressBarValue);
                connect(this, &XMLReader::cancelButtonClicked, _canTest, &Test_FTCommunicationVerify_CanCommunication::slot_CancelButtonClicked);
                testList.append(_canTest);
                _ok = true;
                break;
            }
            //            qDebug() << "Fim do elemento:" << elementName;
        }
    }
    if (!_ok)
    {
        delete _canTest;
    }
}

QVector<XmlData> XMLReader::getXMLData() const
{
    return m_xmlData;
}

Test_Base::TestTypeEnum Test_Base::getType()
{
    return m_testType;
}





