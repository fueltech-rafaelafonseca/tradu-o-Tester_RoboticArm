QT -= gui
QT += serialport
QT += network
QT += websockets
QT += qml

CONFIG += staticlib

LIBS += -L$$OUT_PWD/../Utils/debug -lUtils
INCLUDEPATH += $$PWD/../Utils
DEPENDPATH += $$PWD/../Utils

# Source/Devices/Devices.pro
TEMPLATE = lib
CONFIG += static
QT += core gui widgets qml quick

# inclue headers da pasta Utils para compilar
INCLUDEPATH += $$PWD/../Utils
DEPENDPATH  += $$PWD/../Utils

# linkar com libUtils (será gerada em Utils/debug/libUtils.a)
LIBS += -L$$OUT_PWD/../Utils/debug -lUtils

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Configuration_Controller.cpp \
    Device_Info.cpp \
    Devices_Controller.cpp \
    FT_Prot_V2/FT_Prot_V2.cpp \
    FT_Prot_V2/FT_Prot_V2_Comm.cpp \
    FT_Prot_V2/FT_Prot_V2_Packet.cpp \
    FT_Prot_V2/FT_Prot_V2_Requests.cpp \
    Identity/Identity_Model.cpp \
    Network/ApiService.cpp \
    Network/ComPortsList.cpp \
    Network/Discover_Service.cpp \
    Network/SerialCommunication.cpp \
    Network/SerialCommunicationFT.cpp \
    Network/TCP_Server.cpp \
    ObjectListModel.cpp \
    Payloads/Payload_Base.cpp \
    Payloads/Payload_ID.cpp \
    Payloads/Payload_Unknown.cpp \
    Processes/Connect_Process.cpp \
    Processes/Dummy_Process.cpp \
    Processes/Process_Base.cpp \
    Processes/Process_Controller.cpp \
    Processes/Sync_Process.cpp \
    SerialConnection_Controller.cpp \
    TestResult.cpp \
    TestResult_Controller.cpp \
    Tester_Main_Device.cpp \
    Tests/FTAnalogOutputVerify/Test_FTAnalogOutputVerify_ResponseTime.cpp \
    Tests/FTAnalogOutputVerify/Test_FTAnalogOutputVerify_ValidationVoltage.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_AudioInTest.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_AudioOutTest.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_BluetoothTest.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_CanCommunication.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_EthernetCommunication.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_GPSTest.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_MemoryVerify.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_USBCommunication.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_VideoTest.cpp \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_WifiTest.cpp \
    Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_Act.cpp \
    Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_PreSetCurrent.cpp \
    Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_TriStateDiode.cpp \
    Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_Act.cpp \
    Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_CapacitiveLoad.cpp \
    Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_CurrentPullUp.cpp \
    Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_InductiveLoad.cpp \
    Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_Act.cpp \
    Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_CapacitiveLoad.cpp \
    Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_InductiveLoad.cpp \
    Tests/FTIhmVerify/Test_FTIhmVerify.cpp \
    Tests/FTInputVerify/Test_FTInputVerify_AnalogFrequencyTest.cpp \
    Tests/FTInputVerify/Test_FTInputVerify_DigitalFrequencyTest.cpp \
    Tests/FTInputVerify/Test_FTInputVerify_FixedPullUpTest.cpp \
    Tests/FTInputVerify/Test_FTInputVerify_SelectablePullUpTest.cpp \
    Tests/FTInputVerify/Test_FTInputVerify_ShortVerify.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V0RT.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V25.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V8.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V8RT.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_2V5.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_3V3.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_5VAN.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_Interface3V8.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_Sensors5V.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VBOOST.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VCC.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VPI.cpp \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VPWR.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_AccelerometerGyroscope.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_GearController.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_MAP.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseHall.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseInductiveDifferential.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseInductiveSingle.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMHall.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMInductiveDifferential.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMInductiveSingle.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRBias.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRDifferential.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRSingle.cpp \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_WidebandSensor.cpp \
    XMLReader.cpp

HEADERS += \
    Configuration_Controller.h \
    Device_Info.h \
    Devices_Controller.h \
    FT_Prot_V2/FT_Prot_V2.h \
    FT_Prot_V2/FT_Prot_V2_Comm.h \
    FT_Prot_V2/FT_Prot_V2_Packet.h \
    FT_Prot_V2/FT_Prot_V2_Requests.h \
    IDevice.h \
    IProtocol.h \
    ITest.h \
    Identity/Identity_Model.h \
    Network/ApiService.h \
    Network/ComPortsList.h \
    Network/Discover_Service.h \
    Network/SerialCommunication.h \
    Network/SerialCommunicationFT.h \
    Network/TCP_Server.h \
    ObjectListModel.h \
    Payloads/Payload_Base.h \
    Payloads/Payload_ID.h \
    Payloads/Payload_Unknown.h \
    Processes/Connect_Process.h \
    Processes/Dummy_Process.h \
    Processes/Process_Base.h \
    Processes/Process_Controller.h \
    Processes/Sync_Process.h \
    SerialConnection_Controller.h \
    TestResult.h \
    TestResult_Controller.h \
    Tester_Main_Device.h \
    Tests/FTAnalogOutputVerify/Test_FTAnalogOutputVerify_ResponseTime.h \
    Tests/FTAnalogOutputVerify/Test_FTAnalogOutputVerify_ValidationVoltage.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_AudioInTest.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_AudioOutTest.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_BluetoothTest.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_CanCommunication.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_EthernetCommunication.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_GPSTest.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_MemoryVerify.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_USBCommunication.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_VideoTest.h \
    Tests/FTCommunicationVerify/Test_FTCommunicationVerify_WifiTest.h \
    Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_Act.h \
    Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_PreSetCurrent.h \
    Tests/FTDigitalOutputVerify/HBridge/Test_FTDigitalOutputVerify_HBridge_TriStateDiode.h \
    Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_Act.h \
    Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_CapacitiveLoad.h \
    Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_CurrentPullUp.h \
    Tests/FTDigitalOutputVerify/Ignition/Test_FTDigitalOutputVerify_Ignition_InductiveLoad.h \
    Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_Act.h \
    Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_CapacitiveLoad.h \
    Tests/FTDigitalOutputVerify/Injection/Test_FTDigitalOutputVerify_Injection_InductiveLoad.h \
    Tests/FTIhmVerify/Test_FTIhmVerify.h \
    Tests/FTInputVerify/Test_FTInputVerify_AnalogFrequencyTest.h \
    Tests/FTInputVerify/Test_FTInputVerify_DigitalFrequencyTest.h \
    Tests/FTInputVerify/Test_FTInputVerify_FixedPullUpTest.h \
    Tests/FTInputVerify/Test_FTInputVerify_SelectablePullUpTest.h \
    Tests/FTInputVerify/Test_FTInputVerify_ShortVerify.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V0RT.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V25.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V8.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_1V8RT.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_2V5.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_3V3.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_5VAN.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_Interface3V8.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_Sensors5V.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VBOOST.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VCC.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VPI.h \
    Tests/FTInternalSourceVerify/Test_FTInternalSourceVerify_VPWR.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_AccelerometerGyroscope.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_GearController.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_MAP.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseHall.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseInductiveDifferential.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_PhaseInductiveSingle.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMHall.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMInductiveDifferential.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_RPMInductiveSingle.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRBias.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRDifferential.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_VRSingle.h \
    Tests/FTSensorInputVerify/Test_FTSensorInputVerify_WidebandSensor.h \
    XMLReader.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../Utils/release/ -lUtils
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../Utils/debug/ -lUtils
else:unix: LIBS += -L$$OUT_PWD/../Utils/ -lUtils

#win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../Adjusts/release/ -lAdjusts
#else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../Adjusts/debug/ -lAdjusts
#else:unix: LIBS += -L$$OUT_PWD/../Adjusts/ -lAdjusts

INCLUDEPATH += $$PWD/../Utils
INCLUDEPATH += $$PWD/../Interface

DEPENDPATH += $$PWD/../Utils
DEPENDPATH += $$PWD/../Interface

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Utils/release/libUtils.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Utils/debug/libUtils.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Utils/release/Utils.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Utils/debug/Utils.lib
else:unix: PRE_TARGETDEPS += $$OUT_PWD/../Utils/libUtils.a

#win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Adjusts/release/libAdjusts.a
#else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Adjusts/debug/libAdjusts.a
#else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Adjusts/release/Adjusts.lib
#else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Adjusts/debug/Adjusts.lib
#else:unix: PRE_TARGETDEPS += $$OUT_PWD/../Adjusts/libAdjusts.a

