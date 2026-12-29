#include "Layout/GuideView3D.hpp"

#include "Input/PadHoldLeft.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonLuigiParts.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/GuideView3DState.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutHide.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/GuideView3DNrvAppear.hpp"
#include "Library/Nerve/GuideView3DNrvEnd.hpp"
#include "Library/Nerve/GuideView3DNrvHide.hpp"
#include "Library/Nerve/GuideView3DNrvInvalid.hpp"
#include "Library/Nerve/GuideView3DNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void GuideView3D::control()
{
    s32 newState;
    updateInput();
    if ((rp::isView3DEnabled() ^ 1) != 0) {
        if (mState != cGuideView3DState_Disable) {
            al::startPaneGroupAnim(this, "View3D", "Disable", 1);
            if (al::isNerve((al::LiveActor*)this, &sGuideView3DNrvWait)) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSy3DVolumeTurnOff");
        }
        mState = cGuideView3DState_Disable;
        return;
    }
    bool isBack = rp::isView3DBack();
    GuideView3DState state = mState;
    if (!isBack) {
        if (state != cGuideView3DState_Front) {
            al::startPaneGroupAnim(this, "View3D", "Front", 1);
            if (mState == cGuideView3DState_Disable && al::isNerve((al::LiveActor*)this, &sGuideView3DNrvWait)) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSy3DVolumeTurnOn");
        }
        newState = 1;
    } else {
        if (state != cGuideView3DState_Back) {
            al::startPaneGroupAnim(this, "View3D", "Back", 1);
            if (mState == cGuideView3DState_Disable && al::isNerve((al::LiveActor*)this, &sGuideView3DNrvWait)) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSy3DVolumeTurnOn");
        }
        newState = 2;
    }
    mState = (GuideView3DState)newState;
}

void GuideView3D::updateInput()
{
    if (unk2D != 0 && (al::isPadTriggerUp(0) || al::isPadTriggerDown(0)) && !al::isPadHoldLeft(0) && !al::isPadHoldRight(0) && !al::isNerve((al::LiveActor*)this, &sGuideView3DNrvInvalid)) {
        if ((rp::isView3DEnabled() ^ 1) == 0) {
            if (!rp::isView3DBack()) {
                if (al::isPadTriggerDown(0)) {
                    rp::setView3DBack();
                    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSy3DModeChanged");
                }
            } else if (al::isPadTriggerUp(0)) {
                rp::setView3DFront();
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSy3DModeChanged");
            }
            if (al::isNerve((al::LiveActor*)this, &sGuideView3DNrvInvalid) || al::isNerve((al::LiveActor*)this, &sGuideView3DNrvAppear)) return;
            if (!al::isNerve((al::LiveActor*)this, &sGuideView3DNrvWait)) goto L6C;
        } else {
            if (al::isNerve((al::LiveActor*)this, &sGuideView3DNrvInvalid) || al::isNerve((al::LiveActor*)this, &sGuideView3DNrvAppear)) return;
            if (!al::isNerve((al::LiveActor*)this, &sGuideView3DNrvWait)) goto L6C;
        }
        al::setNerve((al::LiveActor*)this, &sGuideView3DNrvWait);
        return;
    L6C:;
        al::setNerve((al::LiveActor*)this, &sGuideView3DNrvAppear);
    }
}

void rp::hideGuideView3D()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    GuideView3D* guideView3D = commonLayoutHolder->mGuideView3D;
    guideView3D->unk2D = 0;
    al::setNerve((al::LiveActor*)guideView3D, &sGuideView3DNrvHide);
}

GuideView3D::GuideView3D(const al::LayoutInitInfo& info)
    : al::LayoutActor("\227\247\221\314\216\213\220\330\202\350\221\326\202\246\203\130\203\103\203\142\203\140" /* 立体視切り替えスイッチ */)
{
    unk2D = 1;
    mState = cGuideView3DState_Disable;
    al::initLayoutActor(this, info, "GuideView3D", NULL);
    al::createPaneGroup(this, "View3D", 2);
    al::startPaneGroupAnim(this, "View3D", "Disable", 1);
    initNerve(&sGuideView3DNrvHide, 0);
    al::LayoutActor::appear();
}

void rp::setView3DBack()
{
    getGameDataHolder()->mCommonData->mIsView3DBack = true;
}

void rp::setView3DFront()
{
    getGameDataHolder()->mCommonData->mIsView3DBack = false;
}

void GuideView3DNrvEnd::execute(al::NerveKeeper* a1)
{
    GuideView3D* host = (GuideView3D*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "View3D", "End", 0);
    if (!al::isPaneGroupAnimEnd(host, "View3D", 0)) return;
    al::setNerve((al::LiveActor*)host, &sGuideView3DNrvHide);
}

void GuideView3DNrvHide::execute(al::NerveKeeper* a1)
{
    GuideView3D* host = (GuideView3D*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::hideLayout(host);
}

void GuideView3DNrvWait::execute(al::NerveKeeper* a1)
{
    GuideView3D* host = (GuideView3D*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "View3D", "Wait", 0);
    if (!al::isStep(host, 0x4B)) return;
    al::setNerve((al::LiveActor*)host, &sGuideView3DNrvEnd);
}

void GuideView3DNrvAppear::execute(al::NerveKeeper* a1)
{
    GuideView3D* host = (GuideView3D*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::showLayout(host);
        al::startPaneGroupAnim(host, "View3D", "Appear", 0);
    }
    if (!al::isPaneGroupAnimEnd(host, "View3D", 0)) return;
    al::setNerve((al::LiveActor*)host, &sGuideView3DNrvWait);
}

void GuideView3DNrvInvalid::execute(al::NerveKeeper* a1)
{
    GuideView3D* host = (GuideView3D*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::hideLayout(host);
}
