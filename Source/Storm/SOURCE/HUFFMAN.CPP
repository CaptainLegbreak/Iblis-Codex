#include "Storm.h"
#include "CCritSect.h"
#include "D2GameTypes.h"
#include "D2StormLink.h"
#include "stpl.h"
#include "SValidate.h"
#include "huffman.h"
#include "StormApi.h"

// 0x0041D880
CBitInput::CBitInput(void* pInputBuffer)
{
    pInput = (unsigned char*)pInputBuffer;
    nBitBuffer = *(unsigned int*)pInput;
    pInput += 4;
    nBitCount = 32;
}

// 0x0041D8A0
int CBitInput::ReadBit()
{
    int nBit = nBitBuffer & 1;
    nBitBuffer >>= 1;
    if (!--nBitCount)
    {
        nBitBuffer = *(unsigned int*)pInput;
        pInput += 4;
        nBitCount = 32;
    }
    return nBit;
}

// 0x0041D8D0
unsigned int CBitInput::sub_0041D8D0_Peek(unsigned int nBits, unsigned int nMask)
{
    if (nBitCount <= nBits)
    {
        nBitBuffer |= *(unsigned short*)pInput << nBitCount;
        nBitCount += 16;
        pInput += 2;
    }
    return nBitBuffer & nMask;
}

// 0x0041D900
void CBitInput::sub_0041D900_Skip(unsigned int nBits)
{
    nBitBuffer >>= nBits;
    nBitCount -= nBits;
}

// 0x0041D920
CBitOutput::CBitOutput(void* pOutputBuffer, unsigned int nOutputSize)
{
    pOutput = (unsigned char*)pOutputBuffer;
    pOutputStart = (unsigned char*)pOutputBuffer;
    nBytesLeft = nOutputSize;
    nBitBuffer = 0;
    nBitCount = 0;
}

// 0x0041D940
unsigned int CBitOutput::GetSize()
{
    return pOutput - pOutputStart;
}

// 0x0041D950
void CBitOutput::PutBits(unsigned int nValue, unsigned int nBits)
{
    nBitBuffer |= nValue << nBitCount;
    nBitCount += nBits;
    while (nBitCount >= 8)
    {
        if (nBytesLeft)
        {
            *pOutput++ = (unsigned char)nBitBuffer;
            nBytesLeft--;
        }
        nBitBuffer >>= 8;
        nBitCount -= 8;
    }
}

// 0x0041D9A0
void CBitOutput::Flush()
{
    while (nBitCount)
    {
        if (nBytesLeft)
        {
            *pOutput++ = (unsigned char)nBitBuffer;
            nBytesLeft--;
        }
        nBitBuffer >>= 8;
        nBitCount -= nBitCount > 8 ? 8 : nBitCount;
    }
}

// 0x0041D9E0
void CHuffman::EncodeOne(CBitOutput* pOutput, unsigned int nValue)
{
    HUFFNODE* pItem = pItemsByValue[nValue];
    unsigned int nCode = 0;
    unsigned int nBits = 0;
    for (HUFFNODE* pParent = pItem->pParent; pParent; pParent = pParent->pParent)
    {
        nCode = (nCode << 1) | (pParent->pChild != pItem);
        nBits++;
        pItem = pParent;
    }
    pOutput->PutBits(nCode, nBits);
}

// 0x0041EE80
HUFFNODE::HUFFNODE()
{
}

// 0x0041EE90
HUFFNODE::~HUFFNODE()
{
}

// 0x0041E9E0
unsigned int CBitInput::Get(unsigned int nBits, unsigned int nMask)
{
    unsigned int nValue = Peek(nBits, nMask);
    Skip(nBits);
    return nValue;
}

// 0x0041EBC0
unsigned int CHuffmanCache::DecodeOne(CBitInput* input)
{
 unsigned int prefix=input->Peek7();
 HUFFCACHE* entry=&aCache[prefix];
 int cached=entry->nGeneration==nMinValidValue;
 HUFFNODE* node;
 if(cached) {
  if(entry->nBits>7) { input->Skip(7); node=entry->pNode; }
  else { input->Skip(entry->nBits); return entry->nValue; }
 } else node=Root();
 unsigned int depth=0;
 HUFFNODE* seventh=0;
 do {
  node=node->pChild;
  if(input->GetBit()) node=node->m_link.m_next;
  ++depth;
  if(depth==7) seventh=node;
 } while(node->pChild);
 if(!cached) {
  if(depth>7) {
   entry->nGeneration=nMinValidValue;
   entry->nBits=depth;
   entry->pNode=seventh;
  } else {
   unsigned int index=prefix&(0xFFFFFFFF>>(32-depth));
   unsigned int step=1<<depth;
   do {
    HUFFCACHE* e=&aCache[index];
    e->nGeneration=nMinValidValue;
    e->nBits=depth;
    e->nValue=node->nValue;
    index+=step;
   } while(index<=127);
  }
 }
 return node->nValue;
}

// build: symbol ?Next@?$TSLink@UHUFFNODE@@@@QAEPAUHUFFNODE@@XZ 0x0041EA40
// build: symbol ?RawNext@?$TSLink@UHUFFNODE@@@@QAEPAUHUFFNODE@@XZ 0x0041EA50
// build: symbol ??0?$TSLink@UHUFFNODE@@@@QAE@XZ 0x0041EA60
// build: symbol ?Unlink@?$TSLink@UHUFFNODE@@@@QAEXXZ 0x0041EA70
// build: symbol ?Head@?$TSList@UHUFFNODE@@U?$TSGetLink@UHUFFNODE@@@@@@QAEPAUHUFFNODE@@XZ 0x0041EAB0
// build: symbol ??1?$TSLink@UHUFFNODE@@@@QAE@XZ 0x0041EAE0
// build: symbol ?Link@?$TSList@UHUFFNODE@@U?$TSGetLink@UHUFFNODE@@@@@@QAEPAU?$TSLink@UHUFFNODE@@@@PBUHUFFNODE@@@Z 0x0041EB40
// build: symbol ?UnlinkNode@?$TSList@UHUFFNODE@@U?$TSGetLink@UHUFFNODE@@@@@@QAEXPAUHUFFNODE@@@Z 0x0041EB60
// build: symbol ??0?$TSLinkedNode@UHUFFNODE@@@@QAE@XZ 0x0041EBB0
// build: symbol ??1?$TSLinkedNode@UHUFFNODE@@@@QAE@XZ 0x0041ED30
// build: symbol ??0?$TSList@UHUFFNODE@@U?$TSGetLink@UHUFFNODE@@@@@@QAE@XZ 0x0041ED70
// build: symbol ?LinkNode@?$TSList@UHUFFNODE@@U?$TSGetLink@UHUFFNODE@@@@@@QAEXPAUHUFFNODE@@I0@Z 0x0041ED90
// build: symbol ?UnlinkAll@?$TSList@UHUFFNODE@@U?$TSGetLink@UHUFFNODE@@@@@@QAEXXZ 0x0041EE40
template HUFFNODE* TSLink<HUFFNODE>::Next();
template HUFFNODE* TSLink<HUFFNODE>::RawNext();
template TSLink<HUFFNODE>::TSLink();
template void TSLink<HUFFNODE>::Unlink();
template HUFFNODE* TSList<HUFFNODE>::Head();
template TSLink<HUFFNODE>::~TSLink();
template TSLink<HUFFNODE>* TSList<HUFFNODE>::Link(const HUFFNODE*);
template void TSList<HUFFNODE>::UnlinkNode(HUFFNODE*);
template TSList<HUFFNODE>::TSList();
template void TSList<HUFFNODE>::LinkNode(HUFFNODE*, unsigned int, HUFFNODE*);
template void TSList<HUFFNODE>::UnlinkAll();

// build: symbol ??1?$TSList@UHUFFNODE@@U?$TSGetLink@UHUFFNODE@@@@@@QAE@XZ 0x0041F460
template TSList<HUFFNODE>::~TSList();

// 0x0041EED0
HUFFNODE* CHuffman::NewItem(unsigned int nLinkType)
{
    HUFFNODE* pItem = tFreeList.Head();
    if (!pItem)
        pItem = &aItems[nItemsUsed++];
    tItemList.LinkNode(pItem, nLinkType, 0);
    pItem->pParent = 0;
    pItem->pChild = 0;
    return pItem;
}

// 0x0041F350
void CHuffman::IncWeights(HUFFNODE* pItem)
{
    for (; pItem; pItem = pItem->pParent)
    {
        pItem->nWeight++;
        HUFFNODE* pCur = pItem;
        HUFFNODE* pNext;
        for (;;)
        {
            pNext = pCur->m_link.Next();
            if (!pNext || pNext->nWeight >= pItem->nWeight)
                break;
            pCur = pNext;
        }
        if (pCur == pItem)
            continue;
        tItemList.LinkNode(pCur, 2, pItem);
        tItemList.LinkNode(pItem, 2, pNext);
        HUFFNODE* pCurParentChild = pCur->pParent->pChild;
        if (pItem->pParent->pChild == pItem)
            pItem->pParent->pChild = pCur;
        if (pCurParentChild == pCur)
            pCur->pParent->pChild = pItem;
        HUFFNODE* pTemp = pItem->pParent;
        pItem->pParent = pCur->pParent;
        pCur->pParent = pTemp;
        nMinValidValue++;
    }
}

// 0x0041F4A0
CHuffman::CHuffman()
{
    nMinValidValue = 1;
    nItemsUsed = 0;
}

// 0x0041F510
void CHuffman::AddSymbol(unsigned int nValue)
{
    HUFFNODE* pFirst = tItemList.Head();
    HUFFNODE* pItem = tFreeList.Head();
    if (!pItem)
        pItem = &aItems[nItemsUsed++];
    tItemList.LinkNode(pItem, 1, 0);
    pItem->pParent = 0;
    pItem->pChild = 0;
    pItem->nValue = pFirst->nValue;
    pItem->nWeight = pFirst->nWeight;
    pItem->pParent = pFirst;
    pItemsByValue[pItem->nValue] = pItem;
    pItem = tFreeList.Head();
    if (!pItem)
        pItem = &aItems[nItemsUsed++];
    tItemList.LinkNode(pItem, 1, 0);
    pItem->pParent = 0;
    pItem->pChild = 0;
    pItem->nValue = nValue;
    pItem->nWeight = 0;
    pItem->pParent = pFirst;
    pItemsByValue[nValue] = pItem;
    pFirst->pChild = pItem;
    IncWeights(pItem);
}

// 0x0041F6A0
CHuffman::~CHuffman()
{
}

// 0x0041F740
unsigned int CHuffmanCache::Decompress(void* pOutput, unsigned int nOutputSize, CBitInput* pInput)
{
    if (!nOutputSize)
    {
        return 0;
    }
    unsigned char nType = pInput->Get8Bits();
    BuildTree(nType);
    bIsCmp0 = nType == 0;
    unsigned char* pbOut = (unsigned char*)pOutput;
    for (;;)
    {
        unsigned int nValue = DecodeOne(pInput);
        if (nValue == 0x101)
        {
            nValue = pInput->Get8Bits();
            AddSymbol(nValue);
            if (!bIsCmp0)
            {
                IncWeights(pItemsByValue[nValue]);
            }
        }
        if (nValue == 0x100)
        {
            return (unsigned int)(pbOut - (unsigned char*)pOutput);
        }
        *pbOut++ = (unsigned char)nValue;
        if (--nOutputSize == 0)
        {
            return (unsigned int)(pbOut - (unsigned char*)pOutput);
        }
        if (bIsCmp0)
        {
            IncWeights(pItemsByValue[nValue]);
        }
    }
}

// 0x0041F850
unsigned int CHuffman::Compress(CBitOutput* pOutput, void* pvIn, int cbIn, unsigned char nCmpType)
{
    BuildTree(nCmpType);
    bIsCmp0 = nCmpType == 0;
    pOutput->PutBits(nCmpType, 8);
    unsigned char* pbIn = (unsigned char*)pvIn;
    while (cbIn != 0)
    {
        unsigned int nValue = *pbIn++;
        cbIn--;
        if (pItemsByValue[nValue] == 0)
        {
            EncodeOne(pOutput, 0x101);
            pOutput->PutBits(nValue, 8);
            AddSymbol(nValue);
            if (!bIsCmp0)
            {
                IncWeights(pItemsByValue[nValue]);
            }
        }
        else
        {
            EncodeOne(pOutput, nValue);
        }
        if (bIsCmp0)
        {
            IncWeights(pItemsByValue[nValue]);
        }
    }
    EncodeOne(pOutput, 0x100);
    pOutput->Flush();
    return pOutput->GetSize();
}

// 0x0041F920
CHuffmanEncoder::CHuffmanEncoder()
{
}

// 0x0041F930
CHuffmanEncoder::~CHuffmanEncoder()
{
}

// 0x0041F940
CHuffmanDecoder::~CHuffmanDecoder()
{
}

// 0x0041F950
CHuffmanCache::CHuffmanCache()
{
    for (int i = 0; i < 0x80; ++i)
        aCache[i].nGeneration = 0;
}
