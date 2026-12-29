#include "Library/Nw/BaseAnimEvaluator.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void nw::gfx::BaseAnimEvaluator::updateFrame()
{
    f32 stepFrame = mAnimFrameController.mStepFrame;
    if (stepFrame == 0.0f) return;
    f32 newFrame = ((f32 (*)(s32, f32, f32, f32))mAnimFrameController.mPlayPolicy)((s32)mAnimFrameController.mUserData, mAnimFrameController.mStartFrame, mAnimFrameController.mEndFrame, mAnimFrameController.mFrame + stepFrame);
    mAnimFrameController.mLastFrame = mAnimFrameController.mFrame;
    mAnimFrameController.mFrame = newFrame;
    field<u8>(this, 0x58) = 1;
}

void nw::gfx::BaseAnimEvaluator::release()
{
    mAnimGroup = NULL;
}

s32 nw::gfx::BaseAnimEvaluator::tryBind(nw::gfx::AnimGroup* animGroup)
{
    nw::ut::ResDictionary* dictionaryHandle;
    s32 oldMemberIndex;
    s32* newAnimIndicesEnd;
    s32* newMemberIndicesEnd;
    s32 animMemberIndex;
    s32 memberIndex;
    s32 animIndex;
    s32* animIndicesBegin = mAnimIndicesBegin;
    s32 memberNum = animGroup->mResAnimGroup->mMemberNum;
    if (memberNum >= (s32)((u8*)mAnimIndicesEnd + -(s32)animIndicesBegin) >> 2) {
        u32 animIndexCapacity = mAnimIndexCapacity;
        s32 animIndexNum = memberNum;
        if ((s32)(animIndexCapacity & 0x3FFFFFFF) < memberNum) {
            nw::os::IAllocator* animIndexAllocator = mAnimIndexAllocator;
            if (animIndexAllocator && (s32)(animIndexCapacity >> 0x1E) == 1) {
                s32 newAnimIndices = vcall<s32>(animIndexAllocator, 0x8, animIndexNum << 2, 32);
                s32* animIndicesBegin2 = mAnimIndicesBegin;
                s32* animIndicesEnd = mAnimIndicesEnd;
                s32 oldAnimIndexNum = 0;
                if (animIndicesBegin2 != animIndicesEnd) {
                    s32 v5 = newAnimIndices;
                    do {
                        s32 v6 = v5;
                        if (v6 != 0) animIndex = *animIndicesBegin2;
                        animIndicesBegin2 = &animIndicesBegin2[1];
                        if (v6 != 0) field<s32>(v5, 0x0) = animIndex;
                        v5 += 4;
                    } while (animIndicesBegin2 != animIndicesEnd);
                    oldAnimIndexNum = (s32)((u8*)mAnimIndicesEnd + -(s32)mAnimIndicesBegin) >> 2;
                }
                s32* animIndicesBegin3 = mAnimIndicesBegin;
                if (animIndicesBegin3) {
                    nw::os::IAllocator* animIndexAllocator2 = mAnimIndexAllocator;
                    vcall<void>(animIndexAllocator2, 0xC, (s32)animIndicesBegin3);
                }
                mAnimIndicesBegin = (s32*)newAnimIndices;
                mAnimIndicesEnd = (s32*)(newAnimIndices + (oldAnimIndexNum << 2));
                mAnimIndexCapacity = mAnimIndexCapacity & (s32)0xC0000000 | animIndexNum;
            } else {
                animIndexNum = animIndexCapacity & 0x3FFFFFFF;
            }
        }
        newAnimIndicesEnd = &mAnimIndicesBegin[animIndexNum];
    } else {
        newAnimIndicesEnd = &animIndicesBegin[(memberNum < 0 ? 0 : memberNum)];
    }
    mAnimIndicesEnd = newAnimIndicesEnd;
    s32* memberIndicesBegin = mMemberIndicesBegin;
    s32 memberNum2 = mResAnim->mMemberNum;
    if (memberNum2 >= (s32)((u8*)mMemberIndicesEnd + -(s32)memberIndicesBegin) >> 2) {
        s32 memberIndexNum = memberNum2;
        if ((s32)(mMemberIndexCapacity & 0x3FFFFFFF) < memberNum2) {
            if (mMemberIndexAllocator && (s32)(mMemberIndexCapacity >> 0x1E) == 1) {
                nw::os::IAllocator* memberIndexAllocator = mMemberIndexAllocator;
                s32 newMemberIndices = vcall<s32>(memberIndexAllocator, 0x8, memberIndexNum << 2, 32);
                s32* memberIndicesBegin2 = mMemberIndicesBegin;
                s32* memberIndicesEnd = mMemberIndicesEnd;
                s32 oldMemberIndexNum = 0;
                if (memberIndicesBegin2 != memberIndicesEnd) {
                    s32 v13 = newMemberIndices;
                    do {
                        s32 v14 = v13;
                        if (v14 != 0) oldMemberIndex = *memberIndicesBegin2;
                        memberIndicesBegin2 = &memberIndicesBegin2[1];
                        if (v14 != 0) field<s32>(v13, 0x0) = oldMemberIndex;
                        v13 += 4;
                    } while (memberIndicesBegin2 != memberIndicesEnd);
                    oldMemberIndexNum = (s32)((u8*)mMemberIndicesEnd + -(s32)mMemberIndicesBegin) >> 2;
                }
                s32* memberIndicesBegin3 = mMemberIndicesBegin;
                if (memberIndicesBegin3) {
                    nw::os::IAllocator* memberIndexAllocator2 = mMemberIndexAllocator;
                    vcall<void>(memberIndexAllocator2, 0xC, (s32)memberIndicesBegin3);
                }
                mMemberIndicesBegin = (s32*)newMemberIndices;
                mMemberIndicesEnd = (s32*)(newMemberIndices + (oldMemberIndexNum << 2));
                mMemberIndexCapacity = mMemberIndexCapacity & (s32)0xC0000000 | memberIndexNum;
            } else {
                memberIndexNum = mMemberIndexCapacity & 0x3FFFFFFF;
            }
        }
        newMemberIndicesEnd = &mMemberIndicesBegin[memberIndexNum];
    } else {
        newMemberIndicesEnd = &memberIndicesBegin[(memberNum2 < 0 ? 0 : memberNum2)];
    }
    s32 boundNum = 0;
    mMemberIndicesEnd = newMemberIndicesEnd;
    if (memberNum > 0) {
        s32 resetIndex = 0;
        do {
            memberNum--;
            mAnimIndicesBegin[resetIndex] = -1;
            resetIndex++;
        } while (memberNum != 0);
    }
    for (animMemberIndex = 0; animMemberIndex < memberNum2; animMemberIndex++) {
        nw::anim::ResAnim* resAnim = mResAnim;
        s32 membersOffset = resAnim->mMembersOffset;
        s32 animMember = (s32)(membersOffset == 0 ? NULL : (u8*)resAnim + membersOffset + 0x1C);
        if (animMember != 0) {
            s32 animMemberNode = animMember + (animMemberIndex << 4);
            s32 animMemberOffset = field<s32>(animMemberNode, 0x28);
            animMember = animMemberOffset == 0 ? 0 : animMemberNode + animMemberOffset + 0x28;
        }
        s32 nameOffset = field<s32>(animMember, 0x4);
        s32 v21 = animMember + 4;
        if (nameOffset != 0) memberNum = nameOffset + v21;
        nw::anim::ResAnimGroup* resAnimGroup = animGroup->mResAnimGroup;
        if (nameOffset == 0) memberNum = 0;
        s32 membersOffset2 = resAnimGroup->mMembersOffset;
        s32 memberDictionary = (s32)(membersOffset2 == 0 ? NULL : (u8*)resAnimGroup + membersOffset2 + 0x14);
        s32 v23 = memberDictionary;
        s32 v24 = 0;
        if (v23 != v24) {
            v23 = memberNum;
            v24 = 0;
        }
        dictionaryHandle = (nw::ut::ResDictionary*)memberDictionary;
        if (v23 != v24) {
            nw::ut::ResDictionaryNode* memberNode = nw::ut::findDictionaryNode(&dictionaryHandle, (const char*)memberNum, strlen((const char*)memberNum));
            if (memberNode) {
                memberIndex = (s32)((u8*)memberNode + -(s32)dictionaryHandle - 0x1C) >> 4;
                goto LBB;
            }
        }
        memberIndex = -1;
    LBB:;
        if (memberIndex != -1) {
            boundNum++;
            mAnimIndicesBegin[memberIndex] = animMemberIndex;
            mMemberIndicesBegin[animMemberIndex] = memberIndex;
            nw::anim::ResAnimGroup* resAnimGroup2 = animGroup->mResAnimGroup;
            s32 membersOffset3 = resAnimGroup2->mMembersOffset;
            s32 member = (s32)(membersOffset3 == 0 ? NULL : (u8*)resAnimGroup2 + membersOffset3 + 0x14);
            if (member != 0) {
                s32 foundNode = member + (memberIndex << 4);
                s32 foundOffset = field<s32>(foundNode, 0x28);
                member = foundOffset == 0 ? 0 : foundOffset + foundNode + 0x28;
            }
            s32 target = field<s32>(member, 0x18);
            switch (field<s32>(member, 0x10)) {
            case 1:
                field<s32>(target, 0x2B4) = 0;
                break;
            case 2:
                field<s32>(target, 0x2B0) = 0;
                field<s32>(target, 0x2AC) = 0;
                break;
            case 3:
                field<s32>(target, 0x2B0) = 0;
                break;
            case 4:
                field<s32>(target, 0x2D0) = 0;
                break;
            case 5:
                field<s32>(target, 0x2A8) = 0;
                break;
            case 0: default:
                break;
            }
        } else {
            mMemberIndicesBegin[animMemberIndex] = -1;
        }
    }
    mAnimGroup = animGroup;
    if (mResAnim->mMemberNum != boundNum) return (s32)(boundNum != 0 ? (void*)1 : (void*)(s32)0x80000002);
    return 0;
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::BaseAnimEvaluator::getRuntimeTypeInfo()
{
    return &sBaseAnimEvaluatorTypeInfo;
}
