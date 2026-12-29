#include "Player/PlayerDecorationMclAnimCtrl.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSklFrame.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/LinkList.hpp"
#include "Library/Nw/ResAnimGroupMember.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "Player/PlayerDecoration.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHolderParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerDecorationMclAnimCtrl::init()
{

}

void PlayerDecorationMclAnimCtrl::update()
{
    if (al::isExistMclAnim(mPlayerModel)) {
        const char* playerAnimName = al::getPlayingMclAnimName(mPlayerModel);
        PlayerDecorationMclAnimInfo* animInfo = mAnimInfo;
        if (!playerAnimName) {
            if (animInfo->mAnimName) {
                al::clearMclAnim(mDecoration);
                mAnimInfo->mAnimName = NULL;
            }
        } else {
            const char* animName = animInfo->mAnimName;
            if (!animName || !al::isEqualString(playerAnimName, animName)) {
                if (al::tryStartMclAnimIfExist(mDecoration, playerAnimName)) {
                    f32 frame = al::getMclAnimFrame(mPlayerModel);
                    al::setMclAnimFrame(mDecoration, frame);
                    f32 frameRate = al::getMclAnimFrameRate(mPlayerModel);
                    al::setMclAnimFrameRate(mDecoration, frameRate);
                }
                mAnimInfo->mAnimName = playerAnimName;
            }
        }
    }
}

PlayerDecorationMclAnimCtrl::PlayerDecorationMclAnimCtrl(PlayerDecoration* decoration, PlayerModel* playerModel)
{
    mDecoration = decoration;
    mPlayerModel = playerModel;
    mAnimInfo = NULL;
    void* p = operator new[](0xC);
    mAnimInfo = (PlayerDecorationMclAnimInfo*)p;
    field<s32>(p, 0x0) = 0;
    mAnimInfo->unk4 = 0;
    mAnimInfo->unk8 = 0;
}

void al::clearMclAnim(al::LiveActor* actor)
{
    al::AnimPlayerSimple* mclAnim = actor->mModelKeeper->mModelCtr->mMclAnim;
    nw::gfx::AnimEvaluator* animObj = mclAnim->mAnimObj;
    s32 memberNum = animObj->mAnimGroup->mResAnimGroup->mMemberNum;
    s32 v = memberNum - 1;
    if (memberNum - 1 >= 0) {
        do {
            animObj->restoreOriginalValue(v);
            v--;
        } while (v >= 0);
    }
    nw::gfx::AnimEvaluator* animObj2 = mclAnim->mAnimObj;
    animObj2->changeAnim(mclAnim->mEmptyAnim);
}

// Puts back the value that a target had before it was animated.
void nw::gfx::AnimEvaluator::restoreOriginalValue(s32 memberIndex)
{
    nw::anim::ResAnimGroupMemberPtr resAnimGroupMemberPtr;
    nw::gfx::AnimGroup* animGroup = mAnimGroup;
    void** originalValues = animGroup->mOriginalValues;
    s32 v = (s32)((u8*)animGroup->mOriginalValuesEnd + -(s32)originalValues);
    if (v >> 2 != 0) {
        nw::anim::ResAnimGroup* resAnimGroup = animGroup->mResAnimGroup;
        s32 v2 = 0;
        s32 membersOffset = resAnimGroup->mMembersOffset;
        s32 v3 = (s32)(membersOffset == 0 ? (u8*)(void*)v2 : (u8*)resAnimGroup + membersOffset + 0x14);
        if (v3 == 0) {
            v2 = 0;
        } else {
            s32 v4 = v3 + (memberIndex << 4);
            s32 v5 = field<s32>(v4, 0x28);
            if (v5 != 0) v2 = v5 + v4 + 0x28;
        }
        resAnimGroupMemberPtr.mMember = (nw::anim::ResAnimGroupMember*)v2;
        nw::gfx::setAnimValue(&resAnimGroupMemberPtr, animGroup->mTargetObjectsBegin[memberIndex], originalValues[memberIndex]);
        mIsCacheDirty = true;
    }
}
