#pragma once
// Server packet 0x40: sets or clears flags on an item (SCMD_HandleSetItemFlag passes it to ITEM_SetItemFlagFromPacket).

#pragma pack(push, 1)

struct D2GSPacketSrv40
{
    unsigned char nHeader; // 0x00
    unsigned int dwItemGUID; // 0x01
    unsigned int dwFlag; // 0x05
    unsigned int bSet; // 0x09
};

#pragma pack(pop)
