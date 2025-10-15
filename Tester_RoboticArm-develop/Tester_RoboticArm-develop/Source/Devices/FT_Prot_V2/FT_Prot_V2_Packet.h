#ifndef FT_PROT_V2_PACKET_H
#define FT_PROT_V2_PACKET_H

#include <cstdint>
#include <QByteArray>

class FT_Prot_V2_Packet
{
public:
    FT_Prot_V2_Packet();
    FT_Prot_V2_Packet(uint16_t Stmp, uint8_t Grp, uint8_t Cmd, bool isResp);
    FT_Prot_V2_Packet(QByteArray& stream, int& offset);

    bool FromStream(QByteArray& stream, int& offset);
    int ToStream(QByteArray& stream, int& offset);

    uint8_t Flags;
    uint8_t Source;
    uint8_t Destiny;
    uint16_t Stamp;
    uint8_t Group;
    uint8_t Command;
    bool isResponse;
    bool isNACK;
    QByteArray Payload;

    bool transmited;

    int TotalSize();

    static const int Header_Size = 7;
    static const int Header_Sync = 4;
    static const int CRC_Size = 2;
    static const uint8_t Header_SOH = 0x66;
    static const uint8_t Header_EOH = 0x55;
private:
    uint16_t CRC_Calc(QByteArray &buffer, int offset, int totalSize);
    void CRC_Load(QByteArray &buffer, int totalSize);
};

#endif // FT_PROT_V2_PACKET_H
