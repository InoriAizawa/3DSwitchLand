#include "Scene/TitleSceneTitleMenu.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonTouchParts.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/TitleLogo.hpp"
#include "Layout/TitleMenu.hpp"
#include "Library/Controller/PadReplayIsPlaying.hpp"
#include "Library/Controller/PadReplayRestNum.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/TitleSceneNrvStreetPassConfig.hpp"
#include "Library/Nerve/TitleSceneNrvTimeOut.hpp"
#include "Library/Nerve/TitleSceneNrvTimeOutEnd.hpp"
#include "Library/Nerve/TitleSceneNrvTitleEnd.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Scene/TitleScene.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"
#include "Unsorted/sead__ControllerWrapperBase.hpp"

// After 30 seconds without a button it all starts over.
void TitleScene::exeTitleMenu()
{
    TitleMenu* titleMenu;
    s32 menuType;
    bool v = al::isFirstStep((al::IUseNerve*)this);
    if (v) {
        TitleSceneStateStreetPass* stateStreetPass = mStateStreetPass;
        if (!mIsAppearedTitleMenu) {
            if (!stateStreetPass->mIsWindowShown) {
                stateStreetPass->killBackground();
            } else {
                stateStreetPass->openBackground();
            }
        } else {
            stateStreetPass->openBackground();
        }
        mIsAppearedTitleMenu = true;
        TitleSceneStateStreetPass* stateStreetPass2 = mStateStreetPass;
        stateStreetPass2->update();
        if (!mIsDemoEnd) {
            bool isLogoAppeared = mTitleLogo->isAppeared();
            if (!isLogoAppeared) {
                TitleLogo* titleLogo = mTitleLogo;
                titleLogo->appear();
            }
            titleMenu = mTitleMenu;
            menuType = 1;
        } else {
            mNoInputStep = 0;
            TitleLogo* titleLogo2 = mTitleLogo;
            if (titleLogo2->mIsAlive) titleLogo2->kill();
            titleMenu = mTitleMenu;
            menuType = 0;
        }
        titleMenu->setType(menuType);
        mTitleMenu->setActive(true);
        bool isMenuAppeared = mTitleMenu->isAppeared();
        if (!isMenuAppeared) {
            TitleMenu* titleMenu2 = mTitleMenu;
            titleMenu2->appear();
        }
        FileSelectMenu* fileSelectMenu = mFileSelectMenu;
        fileSelectMenu->kill();
        if (mIsDemoEnd) {
            mIsRequestChange3D = true;
            mIsRequestActive3D = true;
            mIsRequestChangePadReplay = false;
            goto L69;
        }
        mTitleMenu->setStreetPassConfigValid(!mStateStreetPass->mIsStreetPassAllowed ? 1 : 0);
        mIsRequestChange3D = true;
        mIsRequestActive3D = true;
        mIsRequestChangePadReplay = true;
    }
    if (!mIsDemoEnd) {
        al::holdSeVolume("\203\136\203\103\203\147\203\213\203\146\203\202" /* タイトルデモ */, 0, 0, 1);
        if (!mIsDemoEnd && al::isStep((al::IUseNerve*)this, 7)) updateBgmVolume();
    }
L69:;
    bool isDecidedConfig = mTitleMenu->isDecidedStreetPassConfig();
    TitleMenu* titleMenu3 = mTitleMenu;
    if (isDecidedConfig) {
        titleMenu3->setActive(false);
        mStateStreetPass->requestConfig();
        al::setNerve((al::LiveActor*)this, &sTitleSceneNrvStreetPassConfig);
        return;
    }
    bool isStart = titleMenu3->isStarted();
    if (!isStart) {
        if (0 != 0) {
            al::endPadReplay(0);
            mTitleMenu->setActive(false);
            al::setNerve((al::LiveActor*)this, &sTitleSceneNrvTimeOutEnd);
            return;
        }
        bool isDecidedStart = mTitleMenu->isStartBackButtonDecided();
        if (isDecidedStart) {
            stopTitleBgm(0x14);
            al::stopAllBgm(0x14);
        }
        if (!mIsDemoEnd) {
            bool v44 = al::isFirstStep((al::IUseNerve*)this);
            if (!v44 && (!al::isPadReplaying(0) || (u32)al::getPadReplayRestNum(0) < 0x14)) al::setNerve((al::LiveActor*)this, &sTitleSceneNrvDemoEndClose);
        } else {
            sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
            s32 v48 = sControllerMgr2->mControllers.mPtrNum;
            if (v48 != 0) sControllerMgr2 = (sead::ControllerMgr*)sControllerMgr2->mControllers.ptrs();
            s32 v49 = v48 != 0 ? field<s32>(sControllerMgr2, 0x0) : 0;
            if ((field<s32>(v49, 0x4) & 0xF0601B) != 0) {
                mNoInputStep = 0;
            } else {
                s32 noInputStep = mNoInputStep + 1;
                mNoInputStep = noInputStep;
                if ((f32)noInputStep > 1800.0f) {
                    mTitleMenu->setActive(false);
                    al::setNerve((al::LiveActor*)this, &sTitleSceneNrvTimeOut);
                }
            }
        }
    } else {
        al::endPadReplay(0);
        mTitleMenu->setActive(false);
        al::setNerve((al::LiveActor*)this, &sTitleSceneNrvTitleEnd);
        bool isDecidedBack = mTitleMenu->isDecidedStartBack();
        if (!isDecidedBack) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyTitleStart");
    }
}
