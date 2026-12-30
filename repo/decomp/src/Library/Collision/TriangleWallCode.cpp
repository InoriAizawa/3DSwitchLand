#include "Library/Collision/TriangleWallCode.hpp"

#include "Library/Collision/JMapData.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/Se.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 al::getWallCode(const al::Triangle& triangle)
{
    JMapInfoIter jMapInfoIter;
    s32 wallCode[2];
    s32 result;
    al::getTriangleAttributes(&jMapInfoIter, triangle);
    JMapInfo* info = jMapInfoIter.mInfo;
    s32 index = jMapInfoIter.mIndex;
    if (info && index >= 0) {
        JMapData* data = info->mData;
        if (data) data = (JMapData*)data->mEntryNum;
        if (index < (s32)data) {
            field<s32>(wallCode, 0x0) = 0;
            s32 itemIndex = info->searchItemInfo("Wall_code");
            if (itemIndex >= 0 && info->getValueFast(index, itemIndex, (s32*)wallCode)) {
                result = field<s32>(wallCode, 0x0);
                return result;
            }
        }
    }
    result = 0;
    return result;
}

al::Se* rp::startSeUnlessMute(al::IUseAudioKeeper* user, const sead::SafeString& name)
{
    if (rp::isMuteBgm()) return NULL;
    return al::startSeByName(user, name);
}

bool rp::isPuppetTouchWall(PlayerBindPuppet* puppet)
{
    bool isTouch;
    PlayerCollision* collision = puppet->getCollision();
    if (!collision->isTouchFrontWall() && !collision->isTouchBackWall() && !collision->isTouchRightWall()) {
        isTouch = collision->isTouchLeftWall();
        if (!isTouch) return isTouch;
    }
    isTouch = true;
    return isTouch;
}

bool rp::isPuppetActionPlaying(PlayerBindPuppet* puppet, const sead::SafeString& actionName)
{
    return puppet->isActionPlaying(actionName);
}
