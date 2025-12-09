#include "DataConverters.h"

int DataConverters::Int32ToArray(qint32 source, char* dest)
{
    dest[0] = ((char)source);
    dest[1] = ((char)(source >> 8));
    dest[2] = ((char)(source >> 16));
    dest[3] = ((char)(source >> 24));
    return 4;
}

int DataConverters::Int32ToArray(qint32 source, QByteArray& dest, int destPos)
{
    return Int32ToArray(source, dest.data() + destPos);
}

QByteArray DataConverters::Int32ToArray(qint32 source)
{
    QByteArray result(4, Qt::Uninitialized);
    Int32ToArray(source, result.data());
    return result;
}

int DataConverters::Int32ToArray_Reversed(qint32 source, char* dest)
{
    dest[3] = ((char)source);
    dest[2] = ((char)(source >> 8));
    dest[1] = ((char)(source >> 16));
    dest[0] = ((char)(source >> 24));
    return 4;
}

int DataConverters::Int32ToArray_Reversed(qint32 source, QByteArray& dest, int destPos)
{
    return Int32ToArray_Reversed(source, dest.data() + destPos);
}

QByteArray DataConverters::Int32ToArray_Reversed(qint32 source)
{
    QByteArray result(4, Qt::Uninitialized);
    Int32ToArray_Reversed(source, result.data());
    return result;
}

qint32 DataConverters::ArrayToInt32(const QByteArray& source, int& offset)
{
    qint32 dest;
    dest  =  (qint32)(source[offset] & 0xFF);
    dest += ((qint32)(source[offset + 1] & 0xFF)) << 8;
    dest += ((qint32)(source[offset + 2] & 0xFF)) << 16;
    dest += ((qint32)(source[offset + 3] & 0xFF)) << 24;
    offset += 4;
    return dest;
}

qint32 DataConverters::ArrayToInt32_Reversed(const QByteArray& source, int& offset)
{
    qint32 dest;
    dest  =  (qint32)(source[offset + 3] & 0xFF);
    dest += ((qint32)(source[offset + 2] & 0xFF)) << 8;
    dest += ((qint32)(source[offset + 1] & 0xFF)) << 16;
    dest += ((qint32)(source[offset] & 0xFF)) << 24;
    offset += 4;
    return dest;
}

quint16 DataConverters::ArrayToUInt16(const QByteArray& source, int& offset, bool reversed)
{
    quint16 dest;
    if (reversed)
    {
        dest  =  (quint16)(source[offset + 1] & 0xFF);
        dest += ((quint16)(source[offset] & 0xFF) << 8);
    }
    else
    {
        dest  =  (quint16)(source[offset] & 0xFF);
        dest += ((quint16)(source[offset + 1] & 0xFF)) << 8;
    }

    offset += 2;
    return dest;
}

int DataConverters::UInt16ToArray(quint16 source, char *dest, bool reversed)
{
    if (reversed)
    {
        dest[1] = ((char)source);
        dest[0] = ((char)(source >> 8));
    }
    else
    {
        dest[0] = ((char)source);
        dest[1] = ((char)(source >> 8));
    }
    return 2;
}

int DataConverters::UInt16ToArray(quint16 source, QByteArray &dest, int destPos, bool reversed)
{
    return UInt16ToArray(source, dest.data() + destPos, reversed);
}

QByteArray DataConverters::UInt16ToArray(quint16 source, bool reversed)
{
    QByteArray result(2, Qt::Uninitialized);
    UInt16ToArray(source, result.data(), reversed);
    return result;
}

int DataConverters::Int64ToArray(qint64 source, char* dest)
{
    const char* buff = reinterpret_cast<const char*>(&source);
    for (size_t i = 0; i < sizeof(buff) ; i++ ) {
        dest[i] = buff[i];
    }
    return sizeof(buff);
}

int DataConverters::Int64ToArray(qint64 source, QByteArray& dest, int destPos)
{
    return Int64ToArray(source, dest.data() + destPos);
}

QByteArray DataConverters::Int64ToArray(qint64 source)
{
    QByteArray result(8, Qt::Uninitialized);
    Int64ToArray(source, result.data());
    return result;
}

qint64 DataConverters::ArrayToInt64(const QByteArray& source, int& offset)
{
    qint64 val = *reinterpret_cast<const qint64*>(source.mid(offset, sizeof(qint64)).data());
    offset+=sizeof(qint64);
    return val;
}

int DataConverters::FloatToArray(float source, char* dest)
{
    unsigned char* data = reinterpret_cast<unsigned char*>(&source);
    dest[0] = (*data++);
    dest[1] = (*data++);
    dest[2] = (*data++);
    dest[3] = (*data);
    return 4;
}

int DataConverters::FloatToArray(float source, QByteArray& dest, int destPos)
{
    return FloatToArray(source, dest.data() + destPos);
}

QByteArray DataConverters::FloatToArray(float source)
{
    QByteArray result(4, Qt::Uninitialized);
    FloatToArray(source, result.data());
    return result;
}

int DataConverters::FloatToArray_Reversed(float source, char* dest)
{
    unsigned char* data = reinterpret_cast<unsigned char*>(&source);
    dest[3] = (*data++);
    dest[2] = (*data++);
    dest[1] = (*data++);
    dest[0] = (*data);
    return 4;
}

int DataConverters::FloatToArray_Reversed(float source, QByteArray& dest, int destPos)
{
    return FloatToArray_Reversed(source, dest.data() + destPos);
}

QByteArray DataConverters::FloatToArray_Reversed(float source)
{
    QByteArray result(4, Qt::Uninitialized);
    FloatToArray_Reversed(source, result.data());
    return result;
}

float DataConverters::ArrayToFloat(const QByteArray& source, int& offset)
{
    float tempVal;
    memcpy(&tempVal, source.constData() + offset, sizeof(tempVal));
    offset += 4;
    return tempVal;
}

float DataConverters::ArrayToFloat_Reversed(const QByteArray& source, int& offset)
{
    QByteArray reverse;
    float tempVal;
    reverse.append(source[offset + 3]);
    reverse.append(source[offset + 2]);
    reverse.append(source[offset + 1]);
    reverse.append(source[offset]);
    memcpy(&tempVal, reverse.constData(), sizeof(tempVal));
    offset += 4;
    return tempVal;
}

int DataConverters::StringToArray(std::string source, char* dest)
{
    strncpy(dest, source.c_str(), source.size());
    return source.size();
}

int DataConverters::StringToArray(std::string source, QByteArray& dest, int destPos)
{
    return StringToArray(source, dest.data() + destPos);
}

QByteArray DataConverters::StringToArray(std::string source)
{
    QByteArray result;
    result.append(source.c_str());
    result.append('\0');
    return result;
}

std::string DataConverters::ArrayToString(const QByteArray& source, int& offset)
{
    std::string dest("");
    int pos = offset;
    while(pos < source.size())
    {
        char data = (char)source[pos];
        pos++;
        if (data == '\0')
        {
            break;
        }
        else
        {
            dest += data;
        }
    }
    offset = pos;
    return dest;
}

QString DataConverters::SizeToHumanFormat(qint64 size)
{
    float num = size;
    QStringList list = { "KB" , "MB" , "GB" , "TB" };
    QStringListIterator i(list);
    QString unit("bytes");

    while(num >= 1024.0 && i.hasNext())
    {
        unit = i.next();
        num /= 1024.0;
    }

    return QString().setNum(num,'f',2) + " " + unit;
}

int DataConverters::UInt32ToArray(quint32 source, char *dest, bool reversed)
{
    if (reversed)
    {
        dest[3] = ((char)source);
        dest[2] = ((char)(source >> 8));
        dest[1] = ((char)(source >> 16));
        dest[0] = ((char)(source >> 24));
    }
    else
    {
        dest[0] = ((char)source);
        dest[1] = ((char)(source >> 8));
        dest[2] = ((char)(source >> 16));
        dest[3] = ((char)(source >> 24));
    }
    return 4;
}

int DataConverters::UInt32ToArray(quint32 source, QByteArray &dest, int destPos, bool reversed)
{
    return UInt32ToArray(source, dest.data() + destPos, reversed);
}

QByteArray DataConverters::UInt32ToArray(quint32 source, bool reversed)
{
    QByteArray result(4, Qt::Uninitialized);
    UInt32ToArray(source, result.data(), reversed);
    return result;
}

quint32 DataConverters::ArrayToUInt32(const QByteArray &source, int &offset, bool reversed)
{
    quint32 dest = 0;
    if (reversed)
    {
        dest  =  ((quint32)(source[offset + 3] & 0xFF));
        dest |= (((quint32)(source[offset + 2] & 0xFF)) << 8);
        dest |= (((quint32)(source[offset + 1] & 0xFF)) << 16);
        dest |= (((quint32)(source[offset] & 0xFF))     << 24);
    }
    else
    {
        dest  =  ((quint32)(source[offset] & 0xFF));
        dest |= (((quint32)(source[offset + 1] & 0xFF)) << 8);
        dest |= (((quint32)(source[offset + 2] & 0xFF)) << 16);
        dest |= (((quint32)(source[offset + 3] & 0xFF)) << 24);
    }

    offset += 4;
    return dest;
}

int DataConverters::ArrayToArray(const QByteArray &source, int &srcOffset, const QByteArray &dest, int dstOffset, int size)
{
    memcpy((void*)(dest.data() + dstOffset), source.constData() + srcOffset, size);
    srcOffset += size;
    return size;
}

bool DataConverters::SegmentedArray(uint32_t section, QByteArray *array, uint32_t sectionSize, QByteArray *result)
{
    result->clear();
    uint32_t sectionStart = section * sectionSize;
    if ((sectionStart + sectionSize) > ((uint32_t) array->size()))
    {
        sectionSize = array->size() - sectionStart;
    }
    result->append(array->mid(sectionStart, sectionSize));
    return true;
}
