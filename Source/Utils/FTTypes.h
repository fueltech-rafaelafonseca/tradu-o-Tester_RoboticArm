#pragma once
#include <QObject>

namespace FTTypes {
enum Languages_Enum {
    Unknown = 0, //0
    Portuguese, //1
    English, //2
    Spanish,//3
    Languages_Enum_End
};
}
Q_DECLARE_METATYPE(FTTypes::Languages_Enum)
