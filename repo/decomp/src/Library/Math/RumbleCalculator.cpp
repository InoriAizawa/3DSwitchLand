#include "Library/Math/RumbleCalculator.hpp"

#include "Library/Math/RumbleCalculatorCosMultLinear.hpp"
#include "Library/Save/SaveDataHeader.hpp"
#include "Library/Save/SaveDataSequenceBase.hpp"
#include "Library/Save/SaveDataSequenceRead.hpp"
#include "Library/Save/SaveDataSequenceWrite.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::RumbleCalculatorCosMultLinear::calc()
{
    sead::Vector3f phases;
    u32 step = mStep;
    u32 maxStep = mMaxStep;
    if (step >= maxStep) {
        mRumble.x = 0.0f;
        mRumble.y = 0.0f;
        mRumble.z = 0.0f;
        return;
    }
    f32 rate = (f32)(u32)step / (f32)(u32)maxStep;
    f32 phase = mCycleNum * (rate * 6.2831855f);
    phases.x = phase;
    f32 x3 = phase + mAxisPhase;
    phases.y = x3;
    phases.z = x3 + mAxisPhase;
    calcValues(&mRumble, phases);
    mRumble.setMul(mRumble, mStrength * (1.0f - rate));
    mStep = (s32)mStep + 1;
}

void al::RumbleCalculatorCosMultLinear::start(u32 maxStep)
{
    if ((s32)maxStep != 0) mMaxStep = maxStep;
    mStep = 0;
    mRumble.x = 0.0f;
    mRumble.y = 0.0f;
    mRumble.z = 0.0f;
}

void al::SaveDataDirector::threadFunc()
{
    al::SaveDataSequenceBase* sequence = mSequence;
    mResult = sequence->threadFunc(mFileName.cstr());
}

void al::requestReadSaveData(const char* fileName, u32 size, u32 version)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mSaveDataDirector->requestRead(fileName, size, version);
}

bool al::SaveDataDirector::requestRead(const char* fileName, u32 size, u32 version)
{
    s32 v;
    if (mIsInvalid) {
        v = 1;
    } else {
        copyString((sead::BufferedSafeString*)&mFileName, fileName, -1);
        mReadSequence->init((al::SaveDataHeader*)mWorkBuffer, (s32)size + 0xC, version);
        mSequence = mReadSequence;
        mResult = al::getInvalidResult();
        mThread->start();
        v = 1;
    }
    return v;
}

void al::requestWriteSaveData(const char* fileName, u32 size, u32 version)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mSaveDataDirector->requestWrite(fileName, size, version);
}

bool al::SaveDataDirector::requestWrite(const char* fileName, u32 size, u32 version)
{
    s32 v;
    if (mIsInvalid) {
        v = 1;
    } else {
        copyString((sead::BufferedSafeString*)&mFileName, fileName, -1);
        mWriteSequence->init((al::SaveDataHeader*)mWorkBuffer, (s32)size + 0xC, version);
        mSequence = mWriteSequence;
        mResult = al::getInvalidResult();
        mThread->start();
        v = 1;
    }
    return v;
}

u8* al::getSaveDataBuffer()
{
    return alProjectInterface::getSystemKit()->mSaveDataDirector->getBuffer();
}

u8* al::SaveDataDirector::getBuffer()
{
    return &mWorkBuffer[12];
}
