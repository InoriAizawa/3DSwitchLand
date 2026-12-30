#include "Library/Collision/TriangleCode.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/Collision/JMapData.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/Triangle.hpp"
#include "Types.hpp"

// Goes straight on to al::getSoundCode, whose result it returns.
s32 al::getTriangleSoundCode(const al::Triangle& triangle)
{
    return al::getSoundCode(triangle);
}

s32 al::getSoundCode(const al::Triangle& triangle)
{
    s32 value;
    JMapInfoIter iter;
    al::getTriangleAttributes(&iter, triangle);
    JMapInfo* info = iter.mInfo;
    s32 index = iter.mIndex;
    s32 code = 0;
    if (info && index >= 0) {
        JMapData* data = info->mData;
        if (data) data = (JMapData*)data->mEntryNum;
        if ((s32)data > index) {
            s32 defaultCode = code;
            value = code;
            s32 itemIndex = info->searchItemInfo("Sound_code");
            if (itemIndex >= 0 && info->getValueFast(index, itemIndex, &value)) {
                code = value;
            } else {
                code = defaultCode;
            }
        }
    }
    return code;
}

s32 al::getFloorCode(const al::Triangle& triangle)
{
    s32 value;
    JMapInfoIter iter;
    al::getTriangleAttributes(&iter, triangle);
    JMapInfo* info = iter.mInfo;
    s32 index = iter.mIndex;
    s32 code = 0;
    if (info && index >= 0) {
        JMapData* data = info->mData;
        if (data) data = (JMapData*)data->mEntryNum;
        if ((s32)data > index) {
            s32 defaultCode = code;
            value = code;
            s32 itemIndex = info->searchItemInfo("Floor_code");
            if (itemIndex >= 0 && info->getValueFast(index, itemIndex, &value)) {
                code = value;
            } else {
                code = defaultCode;
            }
        }
    }
    return code;
}

void al::verticalizeDir(sead::Vector3f* dir, const sead::Vector3f& vertical, const sead::Vector3f& defaultDir)
{
    al::verticalizeVec(dir, vertical, *dir);
    if (al::normalizeOrZero(dir)) *dir = defaultDir;
}

al::ByamlIter* al::getNextKeyPlacementInfo(al::KeyPoseKeeper* keeper)
{
    al::KeyPose* nextKeyPose = keeper->getNextKeyPose();
    return nextKeyPose->mPlacementInfo;
}
