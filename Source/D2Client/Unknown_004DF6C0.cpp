#include "D2LanguageNames.h"
// build: symbol _gaszLanguageNames 0x0072ADA8

#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2SoundEnvironTxt.h"
#include "D2ClientSound.h"
#include "D2SoundTypes.h"
#include "D2SoundApi.h"
#include "FogApi.h"

struct D2SoundEnvironStrc
{
    int nEnviron;
    float fEnvSize;
    float fEnvDiff;
    int nRoomVol;
    int nRoomHF;
    float fDecayTime;
    float fDecayHF;
    int nReflect;
    float fReflectDelay;
    int nReverb;
    float fRevDelay;
    float fRoomRoll;
    float fAirAbsorb;
};

extern int gnSoundEnvironId; // 0x0072ADE4

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


void __fastcall D2SOUND_SetEaxEnvironment(D2SoundEnvironStrc* pEnviron); // 0x00513C50

// 0x004DF630
int __fastcall SOUNDINST_ReadWaveFormat(D2SoundsTxt* pEntry)
{
    if (pEntry->nState != 2)
    {
        FOG_DisplayHalt(&gszEmptyAssertText_006CC837, FOG_GetReturnAddress(), 0x5D);
        exit(-1);
    }

    D2WaveFormatStrc tFormat;
    unsigned int nSize = pEntry->nSize;
    const unsigned char* pSamples = D2SOUNDSMP_ReadWaveHeader((const unsigned int*)pEntry->pData, &nSize, &tFormat);
    if (pSamples && tFormat.wBitsPerSample == 16 && tFormat.nSamplesPerSec == 22050)
    {
        pEntry->unk0x74[0] = (int)pSamples;
        pEntry->unk0x74[1] = nSize;
        pEntry->bStereo = tFormat.nChannels == 2;
        return 1;
    }

    pEntry->bFailed = 1;
    return 0;
}

// 0x004DF6C0
void __fastcall GFXUTIL_ApplySoundEnviron(int nEnvironId)
{
    if (nEnvironId == gnSoundEnvironId)
    {
        return;
    }

    D2SoundEnvironTxtStrc* pTxt = SOUNDHDR_GetSoundEnvironTxtRecord(nEnvironId);
// build: symbol ?D2SOUND_IsEaxEnabled@* 0x00513B70
    if ((D2SOUND_GetSoundMixerOption() == 2 || !nEnvironId) && D2SOUND_IsEaxEnabled())
    {
        D2SoundEnvironStrc tEnviron;
        tEnviron.nEnviron = pTxt->nEAXEnviron;
        tEnviron.fEnvSize = pTxt->nEAXEnvSize / 1000.0;
        tEnviron.fEnvDiff = pTxt->nEAXEnvDiff / 1000.0;
        tEnviron.nRoomVol = pTxt->nEAXRoomVol;
        tEnviron.nRoomHF = pTxt->nEAXRoomHF;
        tEnviron.fDecayTime = pTxt->nEAXDecayTime / 1000.0;
        tEnviron.fDecayHF = pTxt->nEAXDecayHF / 1000.0;
        tEnviron.nReflect = pTxt->nEAXReflect;
        tEnviron.fReflectDelay = pTxt->nEAXReflectDelay / 1000.0;
        tEnviron.nReverb = pTxt->nEAXReverb;
        tEnviron.fRevDelay = pTxt->nEAXRevDelay / 1000.0;
        tEnviron.fRoomRoll = pTxt->nEAXRoomRoll / 1000.0;
        tEnviron.fAirAbsorb = pTxt->nEAXAirAbsorb / 1000.0;
        D2SOUND_SetEaxEnvironment(&tEnviron);
    }

    gnSoundEnvironId = nEnvironId;
}

#include "gen/data/Source/D2Client/Unknown_004DF6C0.inc"
