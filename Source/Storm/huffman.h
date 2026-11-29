#pragma once

struct HUFFNODE : TSLinkedNode<HUFFNODE>
{
    unsigned int nValue;                                    // 0x08
    unsigned int nWeight;                                   // 0x0C
    HUFFNODE* pParent;                                      // 0x10
    HUFFNODE* pChild;                                       // 0x14

    HUFFNODE();
    ~HUFFNODE();
};

// The Huffman coder's bit reader: little-endian, refilled 16 bits at a time when peeking and a dword at a time
// when reading single bits.
struct CBitInput
{
    unsigned char* pInput;                                  // 0x00
    unsigned int nBitBuffer;                                // 0x04
    unsigned int nBitCount;                                 // 0x08

    CBitInput(void* pInputBuffer);                                                          // 0x0041D880
    int ReadBit();                                                             // 0x0041D8A0
    unsigned int sub_0041D8D0_Peek(unsigned int nBits, unsigned int nMask);                 // 0x0041D8D0
    void sub_0041D900_Skip(unsigned int nBits);                                             // 0x0041D900
    unsigned int Get(unsigned int nBits, unsigned int nMask);                  // 0x0041E9E0

    unsigned int Peek(unsigned int nBits, unsigned int nMask)
    {
        if (nBitCount <= nBits)
        {
            nBitBuffer |= *(unsigned short*)pInput << nBitCount;
            nBitCount += 16;
            pInput += 2;
        }
        return nBitBuffer & nMask;
    }
    void Skip(unsigned int nBits)
    {
        nBitBuffer >>= nBits;
        nBitCount -= nBits;
    }
    unsigned int Peek7()
    {
        if (nBitCount <= 7)
        {
            nBitBuffer |= *(unsigned short*)pInput << nBitCount;
            nBitCount += 16;
            pInput += 2;
        }
        return nBitBuffer & 127;
    }
    unsigned int GetBit()
    {
        unsigned int nValue = nBitBuffer & 1;
        nBitBuffer >>= 1;
        if (!--nBitCount)
        {
            nBitBuffer = *(unsigned int*)pInput;
            pInput += 4;
            nBitCount = 32;
        }
        return nValue;
    }
    unsigned int Get8Bits()
    {
        if (nBitCount <= 8)
        {
            nBitBuffer |= *(unsigned short*)pInput << nBitCount;
            nBitCount += 16;
            pInput += 2;
        }
        unsigned int nValue = nBitBuffer & 0xFF;
        nBitBuffer >>= 8;
        nBitCount -= 8;
        return nValue;
    }
};

#include "D2StormBitOutput.h"


// The adaptive Huffman tree. tItemList keeps the nodes sorted by weight; nMinValidValue is bumped whenever
// the tree changes shape, which invalidates the decoder's prefix cache.
struct CHuffman
{
    int bIsCmp0;                                            // 0x0000
    unsigned int nMinValidValue;                            // 0x0004
    HUFFNODE aItems[0x203];                                 // 0x0008
    TSList<HUFFNODE> tFreeList;                             // 0x3050
    TSList<HUFFNODE> tItemList;                             // 0x305C
    unsigned int nItemsUsed;                                // 0x3068
    HUFFNODE* pItemsByValue[0x102];                         // 0x306C

    CHuffman();                                                                             // 0x0041F4A0
    ~CHuffman();                                                                            // 0x0041F6A0
    HUFFNODE* NewItem(unsigned int nLinkType);                                              // 0x0041EED0
    HUFFNODE* AllocateItem(unsigned int nLinkType)
    {
        HUFFNODE* pItem = tFreeList.m_terminator.Next();
        if (!pItem) pItem = &aItems[nItemsUsed++];
        tItemList.LinkNode(pItem, nLinkType, 0);
        pItem->pParent = 0;
        pItem->pChild = 0;
        return pItem;
    }
    HUFFNODE* Root()
    {
        return tItemList.m_terminator.Prev();
    }
    void BuildTree(unsigned char nCmpType);                                                 // 0x0041EF20
    void IncWeights(HUFFNODE* pItem);                                          // 0x0041F350
    void AddSymbol(unsigned int nValue);                                                    // 0x0041F510
    void EncodeOne(CBitOutput* pOutput, unsigned int nValue);                  // 0x0041D9E0
    unsigned int Compress(CBitOutput* pOutput, void* pvIn, int cbIn, unsigned char nCmpType); // 0x0041F850
};

struct CHuffmanEncoder : CHuffman
{
    CHuffmanEncoder();                                                                      // 0x0041F920
    ~CHuffmanEncoder();                                                                     // 0x0041F930
};

// One decoder prefix-cache slot: the tree generation it was filled in, the code length, and the value (codes
// of up to 7 bits) or the node reached after 7 bits.
struct HUFFCACHE
{
    unsigned int nGeneration;                               // 0x00
    unsigned int nBits;                                     // 0x04
    union
    {
        unsigned int nValue;
        HUFFNODE* pNode;
    };                                                      // 0x08
};

struct CHuffmanDecoder : CHuffman
{
    ~CHuffmanDecoder();                                                                     // 0x0041F940
};

// The tree HuffmanDecompress decodes with: the tree plus a 7-bit prefix cache.
struct CHuffmanCache : CHuffman
{
    HUFFCACHE aCache[0x80];                                 // 0x3474

    CHuffmanCache();                                                                        // 0x0041F950
    unsigned int DecodeOne(CBitInput* pInput);                                 // 0x0041EBC0
    unsigned int Decompress(void* pOutput, unsigned int nOutputSize, CBitInput* pInput);   // 0x0041F740
};
