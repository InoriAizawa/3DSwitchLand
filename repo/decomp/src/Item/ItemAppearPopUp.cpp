#include "Item/ItemAppearPopUp.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/CameraCreatorEntry.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/CourseList.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

extern al::CameraCreatorEntry sCameraCreators[15];

s32 CourseId::calcSerialIndex()
{
    return rp::getCourseList()->calcSerialIndex(mWorldIndex, mCourseIndex);
}

void CourseSelectPlayer::calcNearestCourse(s32* courseIndex, f32* rate)
{
    f32 nearRate;
    sead::Vector3f* trans = &al::getTrans(mActor);
    f32 startX = mStartTrans.x;
    f32 currentX = trans->x;
    f32 moveX = mTargetTrans.x - startX;
    if (al::isNearZero(moveX, 0.001f)) {
        *courseIndex = mCourseIndex;
        *rate = 1.0f;
        return;
    }
    f32 moveRate = (currentX - startX) / moveX;
    if (moveRate >= 0.5f) {
        *courseIndex = mCourseIndex;
        nearRate = al::normalize(moveRate, 0.5f, 1.0f);
    } else {
        *courseIndex = mPrevCourseIndex;
        nearRate = 1.0f - al::normalize(moveRate, 0.0f, 0.5f);
    }
    *rate = nearRate;
}

void rp::appearItemBoomerangFlowerPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 boomerangFlower = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
    if (boomerangFlower != 0) boomerangFlower += 0x60;
    vcall<void>(boomerangFlower, 0x8, (s32)&trans, (s32)&quat);
}

void rp::appearItemFireFlowerPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 fireFlower = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
    if (fireFlower != 0) fireFlower += 0x60;
    vcall<void>(fireFlower, 0x8, (s32)&trans, (s32)&quat);
}

void rp::appearItemSuperLeafPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 superLeafSpecial;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x51) == 0) {
        superLeafSpecial = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
        if (superLeafSpecial == 0) goto L19;
    } else {
        superLeafSpecial = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (superLeafSpecial == 0) goto L19;
    }
    superLeafSpecial += 0x60;
L19:;
    vcall<void>(superLeafSpecial, 0x8, (s32)&trans, (s32)&quat);
}

void al::setCameraInterpoleFrame(al::Camera* camera, s32 frame)
{
    if (frame < 0) frame = 0x1E;
    camera->mInterpoleFrame = frame;
}

void* al::findCameraCreator(const char* className)
{
    s32 i = 0;
    while (!al::isEqualString(className, sCameraCreators[i].mClassName)) {
        i++;
        if (i >= 0xF) return NULL;
    }
    return sCameraCreators[i].mCreator;
}

void al::makeMtxFrontUp(sead::Matrix34f* mtx, const sead::Vector3f& front, const sead::Vector3f& up)
{
    sead::Vector3f newUp;
    sead::Vector3f normalFront;
    sead::Vector3f side;
    sead::Vector3f sideTmp;
    f32 frontX = front.x;
    f32 frontY = front.y;
    normalFront.z = front.z;
    normalFront.x = frontX;
    normalFront.y = frontY;
    al::normalize(&normalFront);
    crossProduct(&sideTmp, (sead::Vector3f*)&up, &normalFront);
    side = sideTmp;
    al::normalize(&side);
    crossProduct(&newUp, &normalFront, &side);
    f32 upX = newUp.x;
    f32 upY = newUp.y;
    f32 upZ = newUp.z;
    mtx->m[0][0] = side.x;
    mtx->m[1][0] = side.y;
    mtx->m[2][0] = side.z;
    mtx->m[0][1] = upX;
    mtx->m[1][1] = upY;
    mtx->m[2][1] = upZ;
    mtx->m[0][2] = normalFront.x;
    mtx->m[1][2] = normalFront.y;
    mtx->m[2][2] = normalFront.z;
}
