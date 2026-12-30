#include "Sequence/ProductStateTitleExeRemoveAllFile.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/KuriboTailSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Layout/WindowConfirmSingleStart.hpp"
#include "Layout/WindowConfirmStart.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/ColliderCheckPos.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/AddVelocityToGround.hpp"
#include "Library/Movement/ReboundVelocity.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sound/SeHoldWithParam.hpp"
#include "MapObj/NoteObj.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccess.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllConfirmFirst.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllConfirmSecond.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllFormat.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllResult.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllWait.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ProductStateTitle::exeRemoveAllFile()
{
    ProductStateTitleNrvTitle* nextNerve;
    al::Nerve* cancelNerve;
    bool v = al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllConfirmFirst);
    if (!v) {
        bool v3 = al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllConfirmSecond);
        if (!v3) {
            bool v5 = al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllFormat);
            if (v5) {
                rp::startSaveDataFormat();
                rp::updateSaveDataAccess();
                al::setNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllWait);
                return;
            }
            bool v7 = al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllWait);
            if (!v7) {
                bool v9 = al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllResult);
                if (v9) {
                    nextNerve = &sProductStateTitleNrvTitle;
                    bool v11 = al::isFirstStep((al::IUseNerve*)this);
                    if (v11) rp::startWindowConfirmSingle(mWindowConfirmSingle, "FileRemoveAllResult");
                    if (!mWindowConfirmSingle->mIsAlive) goto L66;
                }
            } else {
                bool isAccessEnd = rp::updateSaveDataAccess();
                if (isAccessEnd) {
                    al::setNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllResult);
                    return;
                }
            }
        } else {
            nextNerve = (ProductStateTitleNrvTitle*)&sProductStateTitleNrvRemoveAllFormat;
            cancelNerve = (al::Nerve*)((u8*)nextNerve + 0xC);
            bool v25 = al::isFirstStep((al::IUseNerve*)this);
            if (v25) rp::startWindowConfirm(mWindowConfirm, (u32)(s32)nextNerve == (u32)(s32)((u8*)cancelNerve + -0x10) ? "FileRemoveAll00" : "FileRemoveAll01");
            WindowConfirm* windowConfirm = mWindowConfirm;
            if (!windowConfirm->mIsAlive) {
                bool isDecidedSecond = windowConfirm->isDecided();
                if (isDecidedSecond) goto L66;
                goto L33;
            }
        }
    } else {
        nextNerve = (ProductStateTitleNrvTitle*)&sProductStateTitleNrvRemoveAllConfirmSecond;
        cancelNerve = (al::Nerve*)((u8*)nextNerve + 0x10);
        bool v31 = al::isFirstStep((al::IUseNerve*)this);
        if (v31) rp::startWindowConfirm(mWindowConfirm, "FileRemoveAll00");
        WindowConfirm* windowConfirm2 = mWindowConfirm;
        if (!windowConfirm2->mIsAlive) {
            bool isDecidedFirst = windowConfirm2->isDecided();
            if (isDecidedFirst) goto L66;
            goto L33;
        }
    }
    return;
L66:;
    al::setNerve((al::LiveActor*)this, nextNerve);
    return;
L33:;
    al::setNerve((al::LiveActor*)this, cancelNerve);
}

void WipeHolder::startOpenAll()
{
    mFadeBlack->tryStartOpen(-1);
    mFadeWhite->tryStartOpen(-1);
    mWipeRing->tryStartOpen(-1);
    mWipeKinopio->tryStartOpen(-1);
    mWipeBox->tryStartOpen(-1);
    mWipeSpecialDokan->tryStartOpen(-1);
    mWipeCurtain->tryStartOpen(-1);
}

void CourseSelectCourse::update()
{
    updateNerve();
}

// The eighth course of world 8, after which the player runs on to the next part of the world by itself.
bool rp::isKoopaRunawayCourse(s32 serialIndex)
{
    s32 result;
    if (getGameDataHolder()->getCurrentFile()->calcSerialIndex(7, 7) == serialIndex) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// Falls; true while it stands on the ground.
bool KuriboTailSearch::updateVelocity()
{
    if (!al::isOnGround(this, 5)) {
        al::addVelocityToGravity(this, 1.3f);
        limitVelocity();
        return false;
    }
    if (!al::isCollidedGroundEdge(this)) {
        al::addVelocityToGround(this, 5, 1.3f);
        al::scaleVelocityExceptDirection(this, al::getOnGroundNormal(this, 5), 0.8f);
    } else {
        al::addVelocityToGravity(this, 1.3f);
    }
    limitVelocity();
    return true;
}
