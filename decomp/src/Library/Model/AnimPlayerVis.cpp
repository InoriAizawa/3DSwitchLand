#include "Library/Model/AnimPlayerVis.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/EmptyResAnim.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::AnimPlayerVis::bindAnim(nw::gfx::AnimEvaluator* animObj)
{
    nw::gfx::Model* gfxModel = mGfxModel;
    nw::gfx::AnimBinding* animBinding = gfxModel->mAnimBinding;
    s32 visibilityAnimGroupIndex = gfxModel->mVisibilityAnimGroupIndex;
    if (visibilityAnimGroupIndex >= 0 && visibilityAnimGroupIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2) {
        s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
        if (maxAnimObjectNumPerGroup > 0) {
            animBinding = (nw::gfx::AnimBinding*)animBinding->mAnimObjectsBegin;
            field<s32>(animBinding, visibilityAnimGroupIndex * maxAnimObjectNumPerGroup * 4) = (s32)animObj;
        }
    }
}

void al::AnimPlayerVis::init(S_001C34A0_* resModel, nw::os::IAllocator* allocator)
{
    s32 description[5];
    void* anim;
    nw::gfx::AnimEvaluator* animObj;
    s32 animNum = field<s32>(resModel->unk98->unk0, 0x74);
    mResourceTable = new al::AnimResourceTable(animNum);
    for (s32 animIndex = 0; animIndex < animNum; animIndex++) {
        S_001C34A0__98_0* s_001C34A0__98_0 = resModel->unk98->unk0;
        s32 v5 = field<s32>(s_001C34A0__98_0, 0x78);
        s32 v6 = (s32)(v5 != 0 ? (u8*)s_001C34A0__98_0 + v5 + 0x78 : NULL);
        if (v6 == 0) {
            anim = NULL;
        } else {
            s32 v7 = v6 + (animIndex << 4);
            s32 v8 = field<s32>(v7, 0x28);
            anim = v8 != 0 ? (void*)(v8 + v7 + 0x28) : NULL;
        }
        s32 v9 = (s32)((u8*)anim + 0x8);
        const char* animName = (const char*)field<s32>(anim, 0x8);
        if (animName) animName = &animName[v9];
        mResourceTable->add(animName, anim);
    }
    nw::gfx::AnimGroup* visibilityAnimGroup = mGfxModel->mVisibilityAnimGroup;
    mEmptyAnim = al::createEmptyResAnim(allocator, "VisibilityAnimation");
    field<s32>(description, 0x4) = 64;
    field<s32>(description, 0x8) = 64;
    field<u8>(description, 0xC) = 0;
    field<s32>(description, 0x0) = (s32)mEmptyAnim;
    field<s32>(description, 0x4) = visibilityAnimGroup->mResAnimGroup->mMemberNum;
    nw::gfx::AnimEvaluator* animEvaluator = (nw::gfx::AnimEvaluator*)vcall<s32>(allocator, 0x8, 0x74, 4);
    if (!animEvaluator) {
        animObj = NULL;
    } else {
        new (animEvaluator) nw::gfx::AnimEvaluator(allocator);
        animObj = animEvaluator;
        animObj->initialize((nw::anim::ResAnim**)description, field<s32>(description, 0x4), field<s32>(description, 0x8), field<s8>(description, 0xC));
    }
    mAnimObj = animObj;
    animObj->tryBind(visibilityAnimGroup);
}
