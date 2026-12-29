#include "Library/Audio/BgmPlayParamList.hpp"

#include "Library/Audio/BgmBeatCounterUpdate.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003EF5E8;
extern u8 data_003EF5E9;
extern s32 data_003EF5EC;
extern s32 data_003EF5F0;
extern s32 data_003EF5F4;

al::BgmPlayParam* al::BgmPlayParamList::find(const char* label)
{
    s32 i = 0;
    if (mParamNum > 0) {
        while (!al::isEqualString(mParams[i].mLabel, label)) {
            i++;
            if (mParamNum <= i) return NULL;
        }
        return &mParams[i];
    }
    return NULL;
}

void al::BgmPlayParamList::init()
{
    al::ByamlIter byamlIter(al::findOrCreateResource("SoundData/BgmTable")->getByml("BgmPlayParamList"));
    al::ByamlIter byamlIter2;
    al::ByamlIter byamlIter3;
    byamlIter.tryGetIterByKey(&byamlIter2, "AllBgmList");
    s32 size = byamlIter2.getSize();
    mParamNum = size;
    mParams = (al::BgmPlayParam*)operator new[](size * 0x30);
    for (s32 i = 0; mParamNum > i; i++) {
        al::BgmPlayParam* params = mParams;
        s32 v8 = i * 3;
        field<s32>(params, v8 * 16) = 0;
        s32 v9 = (s32)((u8*)params + v8 * 16);
        field<s32>(v9, 0x14) = 0;
        field<f32>(v9, 0x4) = -1.0f;
        field<s32>(v9, 0x8) = -1;
        field<s32>(v9, 0xC) = -1;
        field<s32>(v9, 0x10) = -1;
        field<f32>(v9, 0x18) = -1.0f;
        field<s32>(v9, 0x1C) = -1;
        field<s32>(v9, 0x20) = -1;
        field<s32>(v9, 0x24) = -1;
        field<s32>(v9, 0x28) = -1;
        field<u8>(v9, 0x2C) = 0;
        field<u8>(v9, 0x2D) = 0;
        byamlIter2.tryGetIterByIndex(&byamlIter3, i);
        byamlIter3.tryGetStringByKey((const char**)((u8*)mParams + v8 * 16), "Label");
        s32 v14 = (v8 << 4) + 0x14;
        byamlIter3.tryGetStringByKey((const char**)((u8*)mParams + v14), "LabelHurry");
        s32 v17 = (v8 << 4) + 4;
        byamlIter3.tryGetFloatByKey((f32*)((u8*)mParams + v17), "Volume");
        s32 v20 = (v8 << 4) + 8;
        byamlIter3.tryGetIntByKey((s32*)((u8*)mParams + v20), "NumBeat");
        s32 v23 = (v8 << 4) + 0xC;
        byamlIter3.tryGetIntByKey((s32*)((u8*)mParams + v23), "StartSmpl");
        s32 v26 = (v8 << 4) + 16;
        byamlIter3.tryGetIntByKey((s32*)((u8*)mParams + v26), "OneMeasSmpl");
        s32 v29 = (v8 << 4) + 0x18;
        byamlIter3.tryGetFloatByKey((f32*)((u8*)mParams + v29), "VolumeHurry");
        s32 v32 = (v8 << 4) + 0x1C;
        byamlIter3.tryGetIntByKey((s32*)((u8*)mParams + v32), "NumBeatHurry");
        s32 v35 = (v8 << 4) + 32;
        byamlIter3.tryGetIntByKey((s32*)((u8*)mParams + v35), "StartSmplHurry");
        s32 v38 = (v8 << 4) + 0x24;
        byamlIter3.tryGetIntByKey((s32*)((u8*)mParams + v38), "OneMeasSmplHurry");
        s32 v41 = (v8 << 4) + 0x28;
        byamlIter3.tryGetIntByKey((s32*)((u8*)mParams + v41), "KeyNumber");
        s32 v44 = (v8 << 4) + 0x2C;
        byamlIter3.tryGetBoolByKey((bool*)((u8*)mParams + v44), "IsUseHeadPhoneSwap");
        s32 v47 = (v8 << 4) + 0x2D;
        byamlIter3.tryGetBoolByKey((bool*)((u8*)mParams + v47), "IsUseWaterSwap");
        al::BgmPlayParam* params2 = mParams;
        if (field<s32>(params2, v20) <= 0) field<s32>(params2, v20) = data_003EF5EC;
        al::BgmPlayParam* params3 = mParams;
        if (field<s32>(params3, v23) <= 0) field<s32>(params3, v23) = data_003EF5F0;
        al::BgmPlayParam* params4 = mParams;
        if (field<s32>(params4, v41) <= 0) field<s32>(params4, v41) = data_003EF5F4;
        al::BgmPlayParam* params5 = mParams;
        if (field<u8>(params5, v44) == 0) field<u8>(params5, v44) = data_003EF5E8;
        al::BgmPlayParam* params6 = mParams;
        if (field<u8>(params6, v47) == 0) field<u8>(params6, v47) = data_003EF5E9;
        al::BgmPlayParam* params7 = mParams;
        if (field<s32>(params7, v14) == 0) field<s32>(params7, v14) = field<s32>(params7, v8 * 16);
        al::BgmPlayParam* params8 = mParams;
        if (field<f32>(params8, v29) < 0.0f) field<s32>(params8, v29) = field<s32>(params8, v17);
        al::BgmPlayParam* params9 = mParams;
        if (field<s32>(params9, v32) < 0) field<s32>(params9, v32) = field<s32>(params9, v20);
        al::BgmPlayParam* params10 = mParams;
        if (field<s32>(params10, v35) < 0) field<s32>(params10, v35) = field<s32>(params10, v23);
        al::BgmPlayParam* params11 = mParams;
        if (field<s32>(params11, v38) < 0) field<s32>(params11, v38) = field<s32>(params11, v26);
    }
}

al::BgmPlayParamList::BgmPlayParamList()
{
    mParams = NULL;
    mParamNum = 0;
}

bool al::BgmPauseCtrl::pause(s32 kind, s32 fadeFrames)
{
    s32 v;
    mIsPauses[kind] = true;
    if (mPlayer->isPaused()) {
        v = 0;
    } else {
        mPlayer->pause(fadeFrames);
        v = 1;
    }
    return v;
}

bool al::BgmPauseCtrl::resume(s32 kind, s32 fadeFrames)
{
    mIsPauses[kind] = false;
    bool v = mPlayer->isPaused();
    if (v) {
        mPlayer->resume(fadeFrames);
        v = true;
    }
    return v;
}

al::BgmPauseCtrl::BgmPauseCtrl(al::BgmLinePlayer* player)
{
    mPlayer = NULL;
    mIsPauses = NULL;
    void* p = operator new[](2);
    mIsPauses = (bool*)p;
    field<u8>(p, 0x0) = 0;
    mIsPauses[1] = false;
    mPlayer = player;
}

void al::BgmTrackCtrl::applyState(s32 fadeFrames)
{
    setTrackMute(0, mState->mTracks[0] == 0 ? 1 : 0, fadeFrames);
    setTrackMute(1, mState->mTracks[1] == 0 ? 1 : 0, fadeFrames);
    setTrackMute(2, mState->mTracks[2] == 0 ? 1 : 0, fadeFrames);
    setTrackMute(3, mState->mTracks[3] == 0 ? 1 : 0, fadeFrames);
    mPrevState->mTracks[0] = mState->mTracks[0];
    mPrevState->mTracks[1] = mState->mTracks[1];
    mPrevState->mTracks[2] = mState->mTracks[2];
    mPrevState->mTracks[3] = mState->mTracks[3];
}

void al::BgmTrackCtrl::update(bool isUseWaterSwap)
{
    updateState(isUseWaterSwap);
    s32 tracks = mState->mTracks[0];
    if (tracks != mPrevState->mTracks[0]) setTrackMute(0, tracks == 0 ? 1 : 0, 0x23);
    s32 tracks2 = mState->mTracks[1];
    if (tracks2 != mPrevState->mTracks[1]) setTrackMute(1, tracks2 == 0 ? 1 : 0, 0x23);
    s32 tracks3 = mState->mTracks[2];
    if (tracks3 != mPrevState->mTracks[2]) setTrackMute(2, tracks3 == 0 ? 1 : 0, 0x23);
    s32 tracks4 = mState->mTracks[3];
    if (tracks4 != mPrevState->mTracks[3]) setTrackMute(3, tracks4 == 0 ? 1 : 0, 0x23);
    mPrevState->mTracks[0] = mState->mTracks[0];
    mPrevState->mTracks[1] = mState->mTracks[1];
    mPrevState->mTracks[2] = mState->mTracks[2];
    mPrevState->mTracks[3] = mState->mTracks[3];
}

void al::BgmTrackCtrl::updateState(bool isUseWaterSwap)
{
    al::BgmTrackState* state = mState;
    if (!isUseWaterSwap) {
        if (mIsUseHeadPhone) {
            state->mTracks[0] = 0;
            mState->mTracks[1] = 1;
            goto L14;
        }
    } else if (mIsInWater) {
        bool v = mIsUseHeadPhone;
        if (v) {
            state->mTracks[1] = 1;
        } else {
            state->mTracks[1] = 0;
        }
        al::BgmTrackState* state2 = mState;
        if (v) {
            state2->mTracks[2] = 0;
        } else {
            state2->mTracks[2] = 1;
        }
        mState->mTracks[0] = 0;
        goto L11;
    }
    state->mTracks[0] = 1;
    mState->mTracks[1] = 0;
L14:;
    mState->mTracks[2] = 0;
L11:;
    mState->mTracks[3] = 0;
}
