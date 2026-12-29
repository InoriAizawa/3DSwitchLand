#include "Library/Model/AnimPlayerMcl.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/EmptyResAnim.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/PlayPolicyOnetime.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Util/RemoveExtension.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::AnimPlayerMcl::bindAnim(nw::gfx::AnimEvaluator* animObj)
{
    nw::gfx::Model* gfxModel = mGfxModel;
    nw::gfx::AnimBinding* animBinding = gfxModel->mAnimBinding;
    s32 materialAnimGroupIndex = gfxModel->mMaterialAnimGroupIndex;
    if (materialAnimGroupIndex >= 0 && materialAnimGroupIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2) {
        s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
        if (maxAnimObjectNumPerGroup > 0) {
            animBinding = (nw::gfx::AnimBinding*)animBinding->mAnimObjectsBegin;
            field<s32>(animBinding, materialAnimGroupIndex * maxAnimObjectNumPerGroup * 4) = (s32)animObj;
        }
    }
}

void al::AnimPlayerMcl::init(S_001C34A0_* resModel, nw::os::IAllocator* allocator)
{
    s32 description[4];
    s32 bd0[35];
    const char* r11;
    nw::gfx::AnimEvaluator* animObj;
    void* anim;
    s32 animNum = 0;
    s32 v = animNum;
    s32 animIndex = animNum;
    for (;;) {
        S_001C34A0__98_0* s_001C34A0__98_0 = resModel->unk98->unk0;
        if (s_001C34A0__98_0->unk6C <= animIndex) break;
        s32 v3 = field<s32>(s_001C34A0__98_0, 0x70);
        s32 v4 = (s32)(v3 != 0 ? (u8*)s_001C34A0__98_0 + v3 + 0x70 : (u8*)(void*)v);
        if (v4 != 0) {
            s32 v5 = v4 + (animIndex << 4);
            s32 v6 = field<s32>(v5, 0x28);
            v4 = v6 == 0 ? v : v5 + v6 + 0x28;
        }
        s32 v7 = field<s32>(v4, 0x8);
        const char* fileName = (const char*)(v4 + 8);
        if (v7 != 0) fileName = &fileName[v7];
        if (v7 == 0) fileName = (const char*)v;
        bool v8 = al::isEqualSubString(fileName, ".cmcla");
        if (v8) animNum++;
        animIndex++;
    }
    al::AnimResourceTable* resourceTable = new al::AnimResourceTable(animNum);
    s32 j = 0;
    mResourceTable = resourceTable;
    for (;;) {
        S_001C34A0__98_0* s_001C34A0__98_02 = resModel->unk98->unk0;
        if (s_001C34A0__98_02->unk6C <= j) break;
        s32 v11 = field<s32>(s_001C34A0__98_02, 0x70);
        s32 v12 = (s32)(v11 != 0 ? (u8*)s_001C34A0__98_02 + v11 + 0x70 : (u8*)(void*)v);
        if (v12 == 0) {
            anim = NULL;
        } else {
            s32 v13 = v12 + (j << 4);
            s32 v14 = field<s32>(v13, 0x28);
            anim = v14 != 0 ? (void*)(v14 + v13 + 0x28) : (void*)v;
        }
        const char* fileName2 = (const char*)((u8*)anim + 0x8);
        s32 v15 = field<s32>(anim, 0x8);
        if (v15 != 0) fileName2 = &fileName2[v15];
        if (v15 == 0) fileName2 = (const char*)v;
        bool v16 = al::isEqualSubString(fileName2, ".cmcla");
        if (v16) {
            field<s32>(bd0, 0x4) = (s32)bd0 + 0xC;
            field<s32>(bd0, 0x8) = 128;
            field<u8>(bd0, 0x8B) = v;
            field<u8>(bd0, 0xC) = v;
            field<s32>(bd0, 0x0) = (s32)data_003D7ABC;
            s32 v17 = field<s32>(anim, 0x8);
            s32 v18 = (s32)((u8*)anim + 0x8);
            if (v17 != 0) r11 = (const char*)(v17 + v18);
            s32 v19 = field<s32>(bd0, 0x8);
            if (v17 == 0) r11 = (const char*)v;
            al::removeExtensionString(((sead::SafeString*)bd0)->cstr(), v19, r11);
            const char* animName = ((sead::SafeString*)bd0)->cstr();
            mResourceTable->add(animName, anim);
        }
        j++;
    }
    nw::gfx::AnimGroup* materialAnimGroup = mGfxModel->mMaterialAnimGroup;
    mEmptyAnim = al::createEmptyResAnim(allocator, "MaterialAnimation");
    field<s32>(description, 0x4) = 64;
    field<s32>(description, 0x8) = 64;
    field<u8>(description, 0xC) = v;
    field<s32>(description, 0x0) = (s32)mEmptyAnim;
    field<s32>(description, 0x4) = materialAnimGroup->mResAnimGroup->mMemberNum;
    nw::gfx::AnimEvaluator* animEvaluator = (nw::gfx::AnimEvaluator*)vcall<s32>(allocator, 0x8, 0x74, 4);
    if (!animEvaluator) {
        animObj = (nw::gfx::AnimEvaluator*)v;
    } else {
        new (animEvaluator) nw::gfx::AnimEvaluator(allocator);
        animObj = animEvaluator;
        animObj->initialize((nw::anim::ResAnim**)description, field<s32>(description, 0x4), field<s32>(description, 0x8), field<s8>(description, 0xC));
    }
    mAnimObj = animObj;
    animObj->tryBind(materialAnimGroup);
}

bool al::AnimPlayerSimple::updatePlaying()
{
    bool isPlaying = mIsPlaying;
    if (isPlaying) {
        nw::gfx::AnimEvaluator* animObj = mAnimObj;
        if (!(animObj->mAnimFrameController.mStepFrame <= 0.0f) && ((u32)(s32)animObj->mAnimFrameController.mPlayPolicy != (u32)(s32)&nw::gfx::playPolicyOnetime || (mCurrentResource && !(animObj->mAnimFrameController.mEndFrame <= animObj->mAnimFrameController.mFrame)))) return true;
        bindAnim(NULL);
        isPlaying = false;
        mIsPlaying = isPlaying;
    }
    return isPlaying;
}
