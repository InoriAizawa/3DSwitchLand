#include "Save/CoursePresentUtil.hpp"

#include "Layout/SpotlightParts.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Player/PlayerWallActionCheck.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool rp::isExistKinopioHousePresent(s32 serialIndex)
{
    s32 courseId[2];
    new (courseId) CourseId(serialIndex);
    bool isExist = ((CourseId*)courseId)->isKinopioHousePresent();
    if (isExist) {
        KinopioHousePresentData* present = getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(serialIndex);
        if (!present->mIsEmpty && present->hasPresent()) {
            isExist = true;
        } else {
            isExist = false;
        }
    }
    return isExist;
}

bool rp::isExistMysteryBox(s32 serialIndex)
{
    s32 courseId[2];
    new (courseId) CourseId(serialIndex);
    s32 isExist = ((CourseId*)courseId)->isMysteryBox();
    if (isExist != 0) {
        MysteryBoxData* mysteryBox = getGameDataHolder()->getCurrentFile()->getMysteryBox(serialIndex);
        isExist = !mysteryBox->mIsEmpty && mysteryBox->mIsReceived ? 1 : 0;
    }
    return isExist;
}

bool al::CameraVerticalAbsorber::isNeedFollow()
{
    sead::Vector2f playerLayoutPos;
    f32 y;
    bool isNeed;
    playerLayoutPos.x = 0.0f;
    playerLayoutPos.y = 0.0f;
    al::calcLayoutPosFromWorldPos(&playerLayoutPos, rp::getPlayerPos());
    y = playerLayoutPos.y;
    if (y <= 150.0f && y >= -110.0f) {
        bool v3 = rp::isPlayerOnGround();
        if (!v3 && !rp::isPlayerWallJump(v3)) {
            if (rp::isPlayerWallSlide()) {
                sead::Vector3f* vector3f = &rp::getPlayerPos();
                if (mPlayerHeight > vector3f->y) goto L36;
            }
            sead::Vector3f* playerVelocity = rp::getPlayerVelocity();
            f32 speedY = playerVelocity->y;
            if (!(speedY > 0.0f)) speedY = -speedY;
            if (speedY <= 44.0f && !rp::isPlayerBindAction() && mPlayerAirFrame <= 0x19) {
                isNeed = rp::isPlayerFlyPropeller();
                if (!isNeed) return isNeed;
            }
        }
    }
L36:;
    isNeed = true;
    return isNeed;
}
