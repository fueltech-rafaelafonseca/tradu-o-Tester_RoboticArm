# Source/Utils/Utils.pro
TEMPLATE = lib
CONFIG += static
QT += core qml quick
CONFIG += c++17

SOURCES += \
    Translation_Controller.cpp \
    DataConverters.cpp \
    Tasks_Controller.cpp \
    ITask.cpp

HEADERS += \
    Translation_Controller.h \
    FTTypes.h \
    DataConverters.h \
    Tasks_Controller.h \
    ExceptionInfo.h \
    Typedefs.h \
    ITask.h

