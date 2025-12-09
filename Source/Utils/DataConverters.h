#ifndef DATACONVERTERS_H
#define DATACONVERTERS_H


#include <QString>
#include <QStringList>
#include <QStringListIterator>
#include <QByteArray>

class DataConverters
{
public:

    static int Int32ToArray(qint32 source, char* dest);
    static int Int32ToArray(qint32 source, QByteArray& dest, int destPos);
    static QByteArray Int32ToArray(qint32 source);

    static int Int32ToArray_Reversed(qint32 source, char* dest);
    static int Int32ToArray_Reversed(qint32 source, QByteArray& dest, int destPos);
    static QByteArray Int32ToArray_Reversed(qint32 source);

    static qint32 ArrayToInt32(const QByteArray& source, int& offset);
    static qint32 ArrayToInt32_Reversed(const QByteArray& source, int& offset);

    static int Int64ToArray(qint64 source, char* dest);
    static int Int64ToArray(qint64 source, QByteArray& dest, int destPos);
    static QByteArray Int64ToArray(qint64 source);

    static qint64 ArrayToInt64(const QByteArray& source, int& offset);

    static int FloatToArray(float source, char* dest);
    static int FloatToArray(float source, QByteArray& dest, int destPos);
    static QByteArray FloatToArray(float source);

    static int FloatToArray_Reversed(float source, char* dest);
    static int FloatToArray_Reversed(float source, QByteArray& dest, int destPos);
    static QByteArray FloatToArray_Reversed(float source);

    static float ArrayToFloat(const QByteArray& source, int& offset);
    static float ArrayToFloat_Reversed(const QByteArray& source, int& offset);

    static int StringToArray(std::string source, char* dest);
    static int StringToArray(std::string source, QByteArray& dest, int destPos);
    static QByteArray StringToArray(std::string source);

    static std::string ArrayToString(const QByteArray& source, int& offset);

    static QString SizeToHumanFormat(qint64 size);

    static quint16 ArrayToUInt16(const QByteArray& source, int& offset, bool reversed);

    static int UInt16ToArray(quint16 source, char* dest, bool reversed);
    static int UInt16ToArray(quint16 source, QByteArray& dest, int destPos, bool reversed);
    static QByteArray UInt16ToArray(quint16 source, bool reversed);

    static int UInt32ToArray(quint32 source, char* dest, bool reversed);
    static int UInt32ToArray(quint32 source, QByteArray& dest, int destPos, bool reversed);
    static QByteArray UInt32ToArray(quint32 source, bool reversed);

    static quint32 ArrayToUInt32(const QByteArray& source, int& offset, bool reversed);

    static int ArrayToArray(const QByteArray &source, int &srcOffset, const QByteArray &dest, int dstOffset, int size);

    static bool SegmentedArray(uint32_t section, QByteArray* array, uint32_t sectionSize, QByteArray* result);
};

#endif // DATACONVERTERS_H
