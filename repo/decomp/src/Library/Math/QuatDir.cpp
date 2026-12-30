#include "Library/Math/QuatDir.hpp"

#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Sound/Se.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::calcSideDirByQuat(sead::Vector3f* sideDir, al::LiveActor* actor)
{
    al::calcSideDirByQuat(sideDir, al::getQuat(actor));
}

void al::calcSideDirByQuat(sead::Vector3f* sideDir, const sead::Quatf& quat)
{
    f32 x = quat.x;
    f32 w = quat.w;
    f32 y = quat.y;
    f32 z = quat.z;
    sideDir->x = 1.0f - 2.0f * (y * y) - 2.0f * (z * z);
    sideDir->y = x * y * 2.0f + 2.0f * (w * z);
    sideDir->z = x * z * 2.0f - 2.0f * (w * y);
}

void al::calcUpDirByQuat(sead::Vector3f* upDir, al::LiveActor* actor)
{
    al::calcUpDirByQuat(upDir, al::getQuat(actor));
}

void al::calcUpDirByQuat(sead::Vector3f* upDir, const sead::Quatf& quat)
{
    f32 x = quat.x;
    f32 y = quat.y;
    f32 z = quat.z;
    f32 w = quat.w;
    upDir->x = x * y * 2.0f - 2.0f * (w * z);
    upDir->y = 1.0f - 2.0f * (x * x) - 2.0f * (z * z);
    upDir->z = y * z * 2.0f + 2.0f * (w * x);
}

void al::rotateVecByQuat(sead::Vector3f* out, const sead::Quatf& quat, const sead::Vector3f& vec)
{
    f32 y = quat.y;
    f32 z = vec.z;
    f32 x = vec.x;
    f32 x2 = quat.x;
    f32 z2 = quat.z;
    f32 y2 = vec.y;
    f32 w = quat.w;
    f32 productX = y * z - z2 * y2 + w * x;
    f32 productW = -(x2 * x) - y * y2 - z2 * z;
    f32 productY = z2 * x - x2 * z + w * y2;
    f32 x6 = x2 * y2 - y * x + w * z;
    out->x = productX * w - productY * z2 + x6 * y - productW * x2;
    out->y = productY * quat.w + productX * quat.z - x6 * quat.x - productW * quat.y;
    out->z = productY * quat.x - productX * quat.y + x6 * quat.w - productW * quat.z;
}

bool rp::tryKillByMsg(u32 msg, al::LiveActor* actor)
{
    bool isKilled = al::isMsg61(msg);
    if (isKilled) {
        al::startHitReactionDeath(actor);
        actor->kill();
        isKilled = true;
    }
    return isKilled;
}

bool rp::isMsgBlowDown(u32 msg)
{
    bool isBlowDown;
    if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgGororiAttack(msg) && !al::isMsgGororiBigAttack(msg)) {
        isBlowDown = al::isMsg50(msg);
        if (!isBlowDown) return isBlowDown;
    }
    isBlowDown = true;
    return isBlowDown;
}

bool al::isMsgPlayerTrample(u32 msg)
{
    if ((s32)msg != 1) msg = 0;
    return msg;
}

void al::setSeParam(al::Se* sound, s32 index, s32 value)
{
    sound->mVariableNo = index;
    sound->mVariableTrackNo = -1;
    sound->mVariableValue = value;
}

void al::setPaneLocalScale(al::LayoutActor* actor, const sead::SafeString& paneName, const sead::Vector2f& scale)
{
    nw::lyt::Pane* pane = al::getPane(actor, paneName);
    pane->mScale = scale;
    pane->mFlags &= 0xCF;
}
