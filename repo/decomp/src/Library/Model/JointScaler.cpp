#include "Library/Model/JointScaler.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

bool al::JointScaler::calcJoint(nw::gfx::CalculatedTransform* transform, s32 jointIndex)
{
    if (*mIsValid) {
        s32 jointNum = mJointNum;
        s32 i = 0;
        if (jointNum != 0) {
            s32* jointIndices = mJointIndices;
            while (jointIndices[i] != jointIndex) {
                i++;
                if ((u32)jointNum <= (u32)i) return false;
            }
            s32 scaleOffset = i * 3;
            sead::Vector3f* scales = mScales;
            f32 x = field<f32>(scales, scaleOffset * 4 + 0x4);
            f32 x2 = field<f32>(scales, scaleOffset * 4 + 0x8);
            transform->mScale.x = field<f32>(scales, scaleOffset * 4);
            transform->mScale.y = x;
            transform->mScale.z = x2;
            transform->mFlags |= 0x800;
            return true;
        }
    }
    return false;
}

void al::JointScaler::addJoint(al::LiveActor* actor, const char* jointName, const sead::Vector3f& scale)
{
    mJointIndices[mJointNum] = actor->mModelKeeper->findJointIndex(jointName);
    s32 jointNum = mJointNum;
    f32 y = scale.y;
    f32 z = scale.z;
    sead::Vector3f* vector3f = &mScales[jointNum];
    vector3f->x = scale.x;
    vector3f->y = y;
    vector3f->z = z;
    mJointNum++;
}

al::JointScaler::JointScaler(S_001DC9A0_* a1, bool* isValid, s32 maxJointNum)
{
    unk0 = a1;
    mIsValid = isValid;
    mJointIndices = (s32*)operator new[](maxJointNum << 2);
    void* scales = operator new[](maxJointNum * 0xC);
    if (scales) constructArray(scales, (void*)&constructVector3f, 0xC, maxJointNum);
    mJointNum = 0;
    mScales = (sead::Vector3f*)scales;
    mMaxJointNum = maxJointNum;
}
