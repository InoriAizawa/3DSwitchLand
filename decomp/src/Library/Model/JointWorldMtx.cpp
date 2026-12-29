#include "Library/Model/JointWorldMtx.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Null if the model has no such joint; it must be a model with a skeleton.
sead::Matrix34f* al::getJointWorldMtxPtr(nw::gfx::Model* model, s32 jointIndex)
{
    nw::gfx::Model* skeletalModel = model;
    if (skeletalModel) {
        nw::ut::internal::RuntimeTypeInfo* typeInfo = skeletalModel->getRuntimeTypeInfo();
        do {
            if (typeInfo == &sSkeletalModelTypeInfo) goto L10;
            typeInfo = typeInfo->mParent;
        } while (typeInfo);
    }
    skeletalModel = NULL;
L10:;
    s32 skeleton = field<s32>(skeletalModel, 0x220);
    s32 worldMtx = 0;
    s32 worldMtxs = vcall<s32>(skeleton, 0x20);
    if (jointIndex >= 0) {
        s32 worldMtxsBegin = field<s32>(worldMtxs, 0x4);
        s32 sizeQuotient = (s32)(((s64)0x2AAAAAAB * (field<s32>(worldMtxs, 0x8) - worldMtxsBegin)) >> 32);
        if ((sizeQuotient >> 3) - (sizeQuotient >> 0x1F) > jointIndex) worldMtx = worldMtxsBegin + jointIndex * 0x30;
    }
    return (sead::Matrix34f*)worldMtx;
}
