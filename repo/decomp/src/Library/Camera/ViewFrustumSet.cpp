#include "Library/Camera/ViewFrustumSet.hpp"

#include "Library/Audio/BgmLineInfo.hpp"
#include "Library/Clipping/ViewFrustumIsInFrustum.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Sead/Projection.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::eft::EmitterSet::kill()
{
    for (s32 i = 0; mCreatedEmitterNum > i; i++) {
        nw::eft::EmitterInstance* emitters = mEmitters[i];
        if (emitters->mCreateId == mId) mSystem->killEmitter(emitters);
    }
}

// Brings the matrix and the one for the device up to date first.
sead::Matrix44f* sead::Projection::getProjectionMatrix()
{
    if (mIsDirty) {
        updateMatrix(&mMatrix);
        mIsDirty = false;
        mIsDeviceDirty = true;
    }
    if (mIsDeviceDirty) {
        updateDeviceMatrix(&mDeviceMatrix, mMatrix, mDevicePosture);
        mIsDeviceDirty = false;
    }
    return &mMatrix;
}

void al::ViewFrustum::set(sead::Matrix34f* viewMtx, f32 fovyDegree, f32 aspect, f32 near, f32 far)
{
    sead::Matrix34f matrix;
    transposeMatrix(&matrix, viewMtx);
    matrix.m[0][3] = -(viewMtx->m[0][3] * matrix.m[0][0]) - matrix.m[0][1] * viewMtx->m[1][3] - matrix.m[0][2] * viewMtx->m[2][3];
    matrix.m[1][3] = -(viewMtx->m[0][3] * matrix.m[1][0]) - matrix.m[1][1] * viewMtx->m[1][3] - matrix.m[1][2] * viewMtx->m[2][3];
    matrix.m[2][3] = -(viewMtx->m[0][3] * matrix.m[2][0]) - matrix.m[2][1] * viewMtx->m[1][3] - matrix.m[2][2] * viewMtx->m[2][3];
    setByCameraMtx(&matrix, fovyDegree, aspect, near, far);
    mFrontDir.x = -mFrontDir.x;
    mFrontDir.y = -mFrontDir.y;
    mFrontDir.z = -mFrontDir.z;
}

al::BgmLineInfo* al::StageBgmInfo::createLineInfo(const al::ByamlIter& lineList, const char* lineName, const char* stageBgmLabel)
{
    const char* kind;
    const char* label;
    s32 currentLineNum;
    al::ByamlIter lineIter;
    ((al::ByamlIter&)lineList).tryGetIterByKey(&lineIter, lineName);
    void* lineInfo = (void*)lineIter.isValid();
    if (lineInfo) {
        s32 lineNum = lineIter.getSize();
        s32 infoNum = stageBgmLabel ? lineNum + 1 : lineNum;
        void* entries = operator new[](infoNum << 3);
        s32 i = 0;
        s32 firstLineNum = lineIter.getSize();
        if (firstLineNum > 0) {
            do {
                al::ByamlIter entryIter;
                lineIter.tryGetIterByIndex(&entryIter, i);
                entryIter.tryGetStringByKey(&kind, "Kind");
                entryIter.tryGetStringByKey(&label, "Label");
                s32 entry = (s32)((u8*)entries + i * 8);
                i++;
                field<s32>(entry, 0x0) = (s32)kind;
                field<s32>(entry, 0x4) = (s32)label;
                currentLineNum = lineIter.getSize();
            } while (currentLineNum > i);
        }
        if (stageBgmLabel) {
            s32 stageEntry = (s32)((u8*)entries + infoNum * 8 - 0x8);
            field<s32>(stageEntry, 0x0) = (s32)"Stage";
            field<s32>(stageEntry, 0x4) = (s32)stageBgmLabel;
        }
        lineInfo = operator new(8);
        if (lineInfo) {
            field<s32>(lineInfo, 0x0) = 0;
            field<s32>(lineInfo, 0x4) = 0;
        }
        field<s32>(lineInfo, 0x0) = (s32)entries;
        field<s32>(lineInfo, 0x4) = infoNum;
    }
    return (al::BgmLineInfo*)lineInfo;
}
