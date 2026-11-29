#pragma once
// Server packet 0x27 (D2GAME_PACKETS_SendPacket0x27): a unit's overhead message list.

struct D2GSPacketSrv27
{
    unsigned char nHeader; // 0x00
    unsigned char nUnitType; // 0x01
    D2PackedGuidStrc dwUnitGUID; // 0x02
    unsigned char nCount; // 0x06
    unsigned char pad0x07; // 0x07
    D2MessageStrc pMessages[8]; // 0x08
};
