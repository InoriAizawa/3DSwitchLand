#include "System/SafeStringFunctions.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

S_001090CC* func_001090CC(S_001090CC* a0, const sead::SafeString& a1)
{
    a0->unk4 = &a0->unkC;
    a0->unk8 = 128;
    a0->unk0 = (s32)data_003DA510;
    a0->unk4->unk7F = 0;
    a0->unk0 = (s32)data_003DA224;
    ((sead::BufferedSafeString*)a0)->copy(a1);
    a0->unk0 = (s32)data_003D9CBC;
    return a0;
}

PlayerAnimFrameCtrl::PlayerAnimFrameCtrl()
{
    mIsLoop = false;
    mFrame = 0.0f;
    mFrameMax = 0.0f;
    mFrameRate = 1.0f;
    mIsStart = false;
}

void func_001EC3E0()
{

}

sead::FixedSafeString<64>* func_0025590C(sead::FixedSafeString<64>* string)
{
    new (string) sead::FixedSafeString<64>();
    string->copy("");
    return string;
}

S_0027B394* func_0027B394(S_0027B394* a0, const sead::SafeString& a1)
{
    a0->unk4 = &a0->unkC;
    a0->unk8 = 64;
    a0->unk0 = (s32)data_003DA510;
    a0->unk4->unk3F = 0;
    a0->unk0 = (s32)data_003DA288;
    ((sead::BufferedSafeString*)a0)->copy(a1);
    a0->unk0 = (s32)data_003D9D0C;
    return a0;
}

void func_002DD2E4(S_002DD2E4* a0)
{
    a0->unk4 = &a0->unkC;
    a0->unk8 = 0x100;
    a0->unk4->unkFF = 0;
    a0->unk4->unk0 = 0;
    a0->unk0 = (s32)data_003D9CD0;
    a0->unk10C = 0;
}

void func_002DDC58()
{

}

void func_002DDC5C()
{

}

void func_0039A8B4(sead::FixedSafeString<256>* a0)
{
    a0->mStringTop = &a0->mBuffer[0];
    a0->mBufferSize = 0x100;
    ((char*)a0->mStringTop)[255] = 0;
    *((char*)a0->mStringTop) = 0;
    field<s32>(a0, 0x0) = (s32)data_003D9CD0;
}

void sead::WSafeString::assureTermination() const
{

}

void sead::BufferedSafeString::assureTermination() const
{
    ((char*)mStringTop)[mBufferSize - 1] = 0;
}

void sead::WBufferedSafeString::assureTermination() const
{
    ((char16*)mStringTop)[mBufferSize - 1] = 0;
}
