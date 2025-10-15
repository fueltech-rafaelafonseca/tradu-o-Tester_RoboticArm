#include "FT_Prot_V2_Packet.h"

FT_Prot_V2_Packet::FT_Prot_V2_Packet() :
    FT_Prot_V2_Packet(0, 0, 0, false)
{

}

FT_Prot_V2_Packet::FT_Prot_V2_Packet(uint16_t Stmp, uint8_t Grp, uint8_t Cmd, bool isResp) :
    Flags(0),
    Source(0),
    Destiny(0),
    Stamp(Stmp),
    Group(Grp),
    Command(Cmd),
    isResponse(isResp),
    isNACK(false),
    transmited(false)
{

}

FT_Prot_V2_Packet::FT_Prot_V2_Packet(QByteArray &stream, int& offset) :
    FT_Prot_V2_Packet(0, 0, 0, false)
{
    FromStream(stream, offset);
}

bool FT_Prot_V2_Packet::FromStream(QByteArray &stream, int& offset)
{
    int _pos = offset;
    _pos = stream.indexOf(Header_SOH, _pos);
    if (_pos >= 0)
    {
        int _buffSize = stream.size() - _pos;
        if (_buffSize >= Header_Sync)  // tem  dados suficientes para descobrir o tamanho final
        {
            if (stream.at(_pos + 3) == Header_EOH)
            {
                int _dataSize = ((uint8_t)stream[_pos + 1] << 8) + (uint8_t)stream[_pos + 2]; // recupera o tamanho dos dados
                int _packetSize = _dataSize + Header_Sync + Header_Size + CRC_Size;
                if (_buffSize >= _packetSize)  // tem como processar tudo
                {
                    int _crcPos;
                    _crcPos = _pos + _packetSize - CRC_Size;
                    uint16_t _crc = ((uint16_t)((uint8_t)stream[_crcPos]) << 8) + (uint16_t)((uint8_t)stream[_crcPos + 1]);
                    offset = _pos + _packetSize;
                    if (CRC_Calc(stream, _pos, _packetSize) == _crc)
                    {
                        Flags   = stream[_pos + 4];
                        Source  = stream[_pos + 5];
                        Destiny = stream[_pos + 6];
                        Stamp   = ((uint16_t)((uint8_t)stream[_pos + 7]) << 8) + (uint16_t)((uint8_t)stream[_pos + 8]);
                        Group = stream[_pos + 9];
                        Command = stream[_pos + 10];

                        bool _isResp = false;
                        if (Flags & 0x80)
                        {
                            _isResp = true;
                        }
                        isResponse = _isResp;

                        bool _isNACK = false;
                        if (Flags & 0x40)
                        {
                            _isNACK = true;
                        }
                        isNACK = _isNACK;

                        Payload.clear();
                        Payload.append(stream.data() + _pos + Header_Sync + Header_Size, _dataSize);
                        //Payload.resize(_dataSize);
                        //Payload.replace(0, _dataSize, stream.data() + _pos + Header_Sync + Header_Size, _dataSize);
                        return true;
                    }
                }
            }
            else
            {
                offset = _pos + 1;
            }
        }
    }
    return false;
}

int FT_Prot_V2_Packet::ToStream(QByteArray &stream, int &offset)
{
    int _totalSize = TotalSize();
    if ((stream.size() - offset) >= _totalSize)
    {
        // SOH
        stream[offset++] = Header_SOH;

        // SIZE
        int _dataSize = Payload.size();
        stream[offset++] = (uint8_t)(_dataSize >> 8);
        stream[offset++] = (uint8_t)(_dataSize);

        // EOH
        stream[offset++] = Header_EOH;

        // Flags
        if (isResponse)
        {
            Flags |= 0x80;
        }
        if (isNACK)
        {
            Flags |= 0x40;
        }
        stream[offset++] = Flags;

        // SRC
        stream[offset++] = Source;

        // DST
        stream[offset++] = Destiny;

        // STP
        stream[offset++] = (uint8_t)(Stamp >> 8);
        stream[offset++] = (uint8_t)Stamp;

        // CMD
        stream[offset++] = Group;
        stream[offset++] = Command;

        // Payload
        stream.replace(offset, _dataSize, Payload.data(), _dataSize);
        offset += _dataSize;
        offset += CRC_Size;

        CRC_Load(stream, offset);

        return _totalSize;
    }
    return 0;

}

int FT_Prot_V2_Packet::TotalSize()
{
    return Header_Sync + Header_Size + CRC_Size + Payload.size();
}

uint16_t FT_Prot_V2_Packet::CRC_Calc(QByteArray &buffer, int offset, int totalSize)
{
    uint16_t _result = 0xA4D6;
    int _counter;
    for (_counter = Header_Sync; _counter < totalSize - CRC_Size; _counter++)
    {
        uint8_t _tempByte = (uint8_t)buffer[_counter + offset];
        _result ^= (uint16_t)_tempByte;
        if (_result & 0b1)
        {
            _result >>= 1;
            _result |= 0x8000;
        }
        else
        {
            _result >>= 1;
        }
    }
    return _result;

}

void FT_Prot_V2_Packet::CRC_Load(QByteArray &buffer, int totalSize)
{
    uint16_t _CRC = CRC_Calc(buffer, 0, totalSize);
    buffer[totalSize - CRC_Size]     = (uint8_t)(_CRC >> 8);
    buffer[totalSize - CRC_Size + 1] = (uint8_t)(_CRC);
}
