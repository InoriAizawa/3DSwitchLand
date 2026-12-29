#include "Library/LiveActor/ActorRotateY.hpp"

#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::setRotateY(al::LiveActor* actor, f32 rotateY)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    field<f32>(vcall<s32>(poseKeeper, 0x18), 0x4) = rotateY;
}

s32 al::StreetPassSystem::lock()
{
    s32 result = mMessageBox->openMessageBox(mTitleId, (s32)(s32)0xA082C175);
    return (result & (s32)0x80000000) >= 0 ? 0 : (result == (s32)(s32)0xC8A10BF0 ? 1 : 5);
}
