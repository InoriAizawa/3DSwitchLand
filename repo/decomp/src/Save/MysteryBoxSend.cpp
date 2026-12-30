#include "Save/MysteryBoxSend.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaAttackKind.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/HitSensor/HitSensorJointMtx.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void rp::sendMysteryBox(MysteryBoxStreetPass* streetPass)
{
    if (isMiiFilled(getGameDataHolder()->getCurrentFile()->mMii)) {
        GameDataFile* currentFile2 = getGameDataHolder()->getCurrentFile();
        if (currentFile2->mPlayedMysteryBoxStageType >= 0) {
            GameDataFile* currentFile4 = getGameDataHolder()->getCurrentFile();
            streetPass->send(currentFile4->mPlayedMysteryBoxStageType);
        }
    }
}

void rp::setTimerNumber(al::LayoutActor* layout, s32 seconds)
{
    s32 string[3];
    new (((sead::SafeString*)string)) sead::SafeString("TxtTime");
    if (seconds >= 0xA) {
        al::setPaneNumberDigit3(layout, (const char*)((sead::SafeString*)string), seconds, 0);
        return;
    }
    al::setPaneNumberDigit2(layout, (const char*)((sead::SafeString*)string), seconds, 0);
}

bool rp::isLastCastleCleared()
{
    s32 lastCastleIndex = getGameDataHolder()->getCurrentFile()->calcLastCastleIndex();
    return getGameDataHolder()->getCurrentFile()->isCourseCleared(lastCastleIndex);
}

bool Koopa::isDashPoint()
{
    KoopaMovePoint* currentPoint = mMovePointKeeper->getCurrentPoint();
    KoopaAttackKind attackKind = currentPoint->mAttackKind;
    if (attackKind != cKoopaAttackKind_Dash) attackKind = cKoopaAttackKind_Throw;
    return attackKind;
}
