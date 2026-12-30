#include "Layout/WipeRing.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/DualWipeTryStartClose.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Layout/WipeSimpleNrvCloseTypes.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nw/AnimTransform.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

f32 al::getLayoutAnimFrameMax(al::LayoutActor* layout)
{
    al::LayoutAnimator* layoutAnimator = al::getMainAnimator(layout);
    if (!layoutAnimator) return 0.0f;
    return layoutAnimator->getAnimFrameMax();
}

void al::setLayoutAnimFrameRate(al::LayoutActor* layout, f32 frameRate)
{
    al::LayoutAnimator* layoutAnimator = al::getMainAnimator(layout);
    if (layoutAnimator) layoutAnimator->mFrameRate = frameRate;
}

void al::WipeSimple::startClose(s32 step)
{
    mFrameNum = step;
    al::LayoutActor::appear();
    al::startLayoutAnim(this, "Appear");
    if (mFrameNum > 0) {
        f32 frameMax = al::getLayoutAnimFrameMax(this);
        al::setLayoutAnimFrameRate(this, frameMax / (f32)mFrameNum);
    } else {
        al::setLayoutAnimFrameRate(this, 1.0f);
    }
    al::setNerve((al::LiveActor*)this, &sWipeSimpleNrvClose);
}

void WipeRing::kill()
{
    al::LayoutActor* lowerRing = mLowerRing;
    lowerRing->kill();
    al::LayoutActor::kill();
}

void WipeRing::appear()
{
    sead::Vector3f offsetPos;
    sead::Vector3f vector;
    sead::Vector2f screenPos;
    sead::Vector3f cameraPos;
    sead::Vector3f targetPos;
    sead::Vector3f offset;
    sead::Vector3f layoutTrans;
    startClose(-1);
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    offset.setMul(sead::Vector3f::ey, 100.0f);
    vector = offset;
    offsetPos.setAdd(*playerPos, vector);
    targetPos = offsetPos;
    al::getSceneLookAtCamera()->worldPosToCameraPos(&cameraPos, targetPos);
    f32 cameraZ = cameraPos.z;
    if (!(cameraZ < cameraZ) && cameraZ > -100.0f) cameraZ = -100.0f;
    cameraPos.z = cameraZ;
    sead::Viewport* viewport = al::getUpperViewport();
    al::getSceneProjection()->cameraPosToScreenPos(&screenPos, cameraPos, *viewport);
    f32 screenX = screenPos.x;
    if (screenX < -178.0f) {
        screenX = -178.0f;
    } else if (screenX > 178.0f) {
        screenX = 178.0f;
    }
    screenPos.x = screenX;
    f32 screenY = screenPos.y;
    if (screenY < -98.0f) {
        screenY = -98.0f;
    } else if (screenY > 98.0f) {
        screenY = 98.0f;
    }
    layoutTrans.x = screenX;
    layoutTrans.y = screenY;
    layoutTrans.z = 0.0f;
    al::setLayoutTrans(this, layoutTrans);
    al::LayoutActor* lowerRing = mLowerRing;
    lowerRing->appear();
}

WipeRing::WipeRing(const al::LayoutInitInfo& info)
    : al::WipeSimple("\212\333\203\217\203\103\203\166" /* 丸ワイプ */, "WipeRing", info, NULL), mLowerRing(NULL)
{
    mLowerRing = al::createLayoutAppearWait("\203\217\203\103\203\166\203\212\203\223\203\117[\211\272]" /* ワイプリング[下] */, "WipeRingD", info);
}

f32 al::LayoutAnimator::getAnimFrameMax()
{
    return (f32)(u32)mAnimTransform->getFrameSize();
}

void sead::Camera::worldPosToCameraPos(sead::Vector3f* out, const sead::Vector3f& worldPos)
{
    transformVector(out, &mMatrix, (sead::Vector3f*)&worldPos);
}
