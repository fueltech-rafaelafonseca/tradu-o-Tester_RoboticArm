QT += quick
QT += core gui
QT += qml
QT += serialport
QT += svg

SOURCES += \
        Colorconfig_ViewModel.cpp \
        Login_ViewModel.cpp \
        Main_ViewModel.cpp \
        ProductRead_ViewModel.cpp \
        TestList_Group_ViewModel.cpp \
        TestList_Item_ViewModel.cpp \
        TestList_ViewModel.cpp \
        TestResult_Group_ViewModel.cpp \
        TestResult_ItemError_ViewModel.cpp \
        TestResult_Item_ViewModel.cpp \
        TestResult_RepairSuggestion_ViewModel.cpp \
        TestResult_ViewModel.cpp \
        WiFi_Item_ViewModel.cpp \
        WiFi_ViewModel.cpp \
        main.cpp

RESOURCES += qml.qrc

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


HEADERS += \
    Colorconfig_ViewModel.h \
    Login_ViewModel.h \
    Main_ViewModel.h \
    ProductRead_ViewModel.h \
    TestList_Group_ViewModel.h \
    TestList_Item_ViewModel.h \
    TestList_ViewModel.h \
    TestResult_Group_ViewModel.h \
    TestResult_ItemError_ViewModel.h \
    TestResult_Item_ViewModel.h \
    TestResult_RepairSuggestion_ViewModel.h \
    TestResult_ViewModel.h \
    WiFi_Item_ViewModel.h \
    WiFi_ViewModel.h

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../Devices/release/ -lDevices
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../Devices/debug/ -lDevices
else:unix: LIBS += -L$$OUT_PWD/../Devices/ -lDevices

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../Utils/release/ -lUtils
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../Utils/debug/ -lUtils
else:unix: LIBS += -L$$OUT_PWD/../Utils/ -lUtils

INCLUDEPATH += $$PWD/../Devices
INCLUDEPATH += $$PWD/../Devices/Identity
INCLUDEPATH += $$PWD/../Utils

DEPENDPATH += $$PWD/../Devices
DEPENDPATH += $$PWD/../Utils

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Devices/release/libDevices.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Devices/debug/libDevices.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Devices/release/Devices.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Devices/debug/Devices.lib
else:unix: PRE_TARGETDEPS += $$OUT_PWD/../Devices/libDevices.a

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Utils/release/libUtils.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Utils/debug/libUtils.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Utils/release/Utils.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Utils/debug/Utils.lib
else:unix: PRE_TARGETDEPS += $$OUT_PWD/../Utils/libUtils.a

DISTFILES += \
    Assets/config.xml \
    Assets/sensores_entrada.json \
    Assets/teste_acel_giro.xml

TRANSLATIONS +=
# Permitir includes em ../Utils
INCLUDEPATH += $$PWD/../Utils
DEPENDPATH  += $$PWD/../Utils

RESOURCES += ../translations.qrc




