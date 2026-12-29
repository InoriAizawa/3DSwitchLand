#include "Library/Sead/ProjectionScreenPos.hpp"

#include "Item/CoinRotateInWater.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

const char* al::toCString(const sead::SafeString& string)
{
    return string.cstr();
}

void rp::rotateCoin(al::LiveActor* actor, const sead::Quatf& poseQuat, f32 offsetDegree)
{
    if (!al::isInWater(al::getTrans(actor))) {
        al::setQuatRotatedYDirDegree(actor, poseQuat, rp::getCoinRotateY() + offsetDegree);
        return;
    }
    al::setQuatRotatedYDirDegree(actor, poseQuat, rp::getCoinRotateYInWater() + offsetDegree);
}

void sead::Projection::cameraPosToScreenPos(sead::Vector2f* out, const sead::Vector3f& cameraPos, const sead::Viewport& viewport)
{
    sead::Vector3f vector;
    doCameraPosToScreenPos(&vector, cameraPos);
    ((sead::Viewport&)viewport).project(out, *(sead::Vector2f*)&vector);
}

void al::stopScene(s32 frame)
{
    al::Scene* scene = al::getCurrentScene();
    if (!scene) return;
    scene->requestStop(frame);
}

void rp::hidePuppetModel(PlayerBindPuppet* puppet)
{
    puppet->hideModel();
}

s32 rp::getGoalHeightRate()
{
    PlaySession* playSession = getPlaySession();
    s32 courseIndex = playSession->mCourseIndex;
    return getGameDataHolder()->getCurrentFile()->getGoalHeightRate(courseIndex);
}
