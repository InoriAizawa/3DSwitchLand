#include "Layout/CourseSelectLayout.hpp"

#include "Layout/ActionSeCtrl.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonLuigi.hpp"
#include "Layout/CourseSelectBG.hpp"
#include "Layout/CourseSelectFrame.hpp"
#include "Layout/CourseSelectMap.hpp"
#include "Layout/CourseSelectMario.hpp"
#include "Layout/CourseSelectWorldButton.hpp"
#include "Layout/WipeRing.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectLayoutNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nw/AnimTransform.hpp"
#include "Raw.hpp"
#include "Save/CourseState.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CourseSelectFrame::setCollectCoinScale(bool isCourseClosed)
{
    if (!isCourseClosed) {
        al::freezePaneGroupAnimEnd(this, "CCoinTotal", "CCoinTScaleDown", 0);
    } else {
        al::freezePaneGroupAnimEnd(this, "CCoinTotal", "CCoinTScaleUp", 0);
    }
    mIsCourseClosed = isCourseClosed;
}

CourseSelectLayout::CourseSelectLayout(const char* a1, ProductStageStartParam* a2, al::ActorInitInfo* a3, s32 a4)
{
    s32 b20[2];
    mStartParam = a2;
    mFrame = NULL;
    mSerialIndex = 0;
    initNerve(&sCourseSelectLayoutNrvWait, 0);
    mBG = new CourseSelectBG((al::LayoutInitInfo*)a4, a2);
    mMap = new CourseSelectMap(*(al::LayoutInitInfo*)a4, a2);
    mMarioCursor = new CourseSelectMario(*(al::LayoutInitInfo*)a4);
    mLuigiButton = new ButtonLuigi(*(al::LayoutInitInfo*)a4);
    s32 v9 = mStartParam->calcSerialIndex();
    mSerialIndex = v9;
    new (b20) CourseId(v9);
    s32 v12 = ((CourseId*)b20)->isSpecialWorld();
    mWorldButton = new CourseSelectWorldButton(*(al::LayoutInitInfo*)a4, v12);
    CourseSelectBG* bG = mBG;
    bG->appear();
    CourseSelectMap* map = mMap;
    map->appear();
    CourseSelectMario* marioCursor = mMarioCursor;
    marioCursor->appear();
    CourseSelectWorldButton* worldButton = mWorldButton;
    worldButton->appear();
    ButtonLuigi* luigiButton = mLuigiButton;
    luigiButton->appear();
    CourseSelectFrame* p7 = new CourseSelectFrame("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\203\164\203\214\201\133\203\200" /* コースセレクトフレーム */);
    mFrame = p7;
    vcall<void>(p7, 0x28, (s32)a3, a4);
    bool v27 = isCourseClosed(mSerialIndex);
    mFrame->setCollectCoinScale(v27);
    mMarioCursor->mPointTransX = &mMap->mPointTransX[0];
    ProductStageStartParam* startParam = mStartParam;
    s32 worldIndex = startParam->getWorldIndex();
    mWorldButton->setWorld(worldIndex);
}

void CourseSelectWorldButton::setWorld(s32 worldIndex)
{
    mWorldIndex = worldIndex;
    updateWorlds();
}

void al::freezePaneGroupAnimEnd(al::LayoutActor* layout, const char* groupName, const char* animName, s32 animIndex)
{
    f32 animFrameMax;
    al::LayoutAnimator* layoutAnimator = al::getMainAnimator(layout);
    if (!layoutAnimator) {
        animFrameMax = 0.0f;
    } else {
        animFrameMax = layoutAnimator->getAnimFrameMax(sead::SafeString(animName));
    }
    layout->mLayoutKeeper->mCurrentAnimator = layout->mLayoutKeeper->findPaneGroup(groupName)->startFreezeAnim(animName, animIndex, animFrameMax);
    al::ActionEffectCtrl* actionEffectCtrl = layout->mActionEffectCtrl;
    if (actionEffectCtrl) actionEffectCtrl->startAction(animName);
    if (layout->mActionSeCtrl) layout->mActionSeCtrl->startAction(animName);
}

f32 al::LayoutAnimator::getAnimFrameMax(const sead::SafeString& animName)
{
    return (f32)(u32)mLayoutKeeper->findAnimTransform(animName)->getFrameSize();
}
