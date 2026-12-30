#include "Library/Collision/JMapInfoValue.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/ButtonTouchParts.hpp"
#include "Library/Collision/JMapData.hpp"
#include "Library/Collision/KCollisionServerPrism.hpp"
#include "Library/Controller/PadReplayWrapper.hpp"
#include "Library/HitSensor/HitSensorDirector.hpp"
#include "Library/HitSensor/SensorPlayerOnly.hpp"
#include "Library/LiveActor/ActorAnimEnd.hpp"
#include "Library/LiveActor/ActorSensorAdd.hpp"
#include "Library/LiveActor/ActorSensorTypeCheck.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/ControllerWrapper.hpp"
#include "Library/Sound/SoundArchiveAccessor.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool JMapInfo::getValueFast(s32 entryIndex, s32 itemIndex, s32* value)
{
    s32 rawValue;
    s32 isRead;
    JMapData* data = mData;
    s32 item = (s32)((u8*)data + itemIndex * 12 + 0x10);
    u8 type = field<u8>(item, 0xB);
    s32 entries = (s32)((u8*)data + data->mDataOffset);
    s32 valueOffset = entryIndex * data->mEntrySize + field<u16>(item, 0x8);
    s32 itemType = type;
    s32 wantedType = 0;
    if (itemType != wantedType) {
        itemType = type;
        wantedType = 3;
    }
    if (itemType == wantedType) {
        rawValue = field<s32>(valueOffset, entries);
    } else if (type == 4) {
        rawValue = field<u16>(valueOffset, entries);
    } else {
        if (type != 5) {
            isRead = 0;
            return isRead;
        }
        rawValue = field<u8>(valueOffset, entries);
    }
    *value = lsr(rawValue & field<s32>(item, 0x4), field<u8>(item, 0xA));
    isRead = 1;
    return isRead;
}

// The index of the column, or -1.
s32 JMapInfo::searchItemInfo(const char* key)
{
    s32 itemIndex;
    JMapData* data = mData;
    if (data) {
        s32 itemNum = data->mItemNum;
        s32 hash = al::calcHashCode(key);
        if (itemNum <= 0) {
            itemIndex = 0;
        } else {
            itemIndex = itemNum & 1;
            s32 i = 0;
            if (itemIndex > 0) {
                JMapData* firstData = mData;
                while (field<s32>(firstData, i * 12 + 0x10) != hash) {
                    i++;
                    if (itemIndex <= i) goto L1C;
                }
                itemIndex = i;
                return itemIndex;
            }
        }
    L1C:;
        if (itemIndex >= itemNum) return -1;
        JMapData* loopData = mData;
        for (;;) {
            s32 itemWord = itemIndex * 3;
            if (field<s32>(loopData, itemWord * 4 + 0x10) == hash) return itemIndex;
            if (field<s32>(loopData, itemWord * 4 + 0x1C) == hash) break;
            itemIndex += 2;
            if (itemNum <= itemIndex) return -1;
        }
        return itemIndex + 1;
    }
    return -1;
}

void al::getTriangleAttributes(JMapInfoIter* out, const al::Triangle& triangle)
{
    void* prism = triangle.mPrism;
    if (prism) {
        al::getPrismAttributes(out, triangle.mCollisionParts->mCollisionServer, (al::KCPrismData*)prism);
        return;
    }
    out->mInfo = NULL;
    out->mIndex = -1;
}

al::PadReplayWrapper* al::getPadReplayWrapper(s32 port)
{
    al::PadReplayWrapper* wrapper;
    sead::ControllerMgr* controllerMgr = sControllerMgr;
    sead::Controller* controller = controllerMgr->mControllers.at(port);
    s32 wrappersOffset = controller->mWrappersOffset;
    s32 node = (s32)((u8*)controller->mWrappers.mStartEnd.mNext + -wrappersOffset);
    while (node != (s32)((u8*)controller + -controller->mWrappersOffset + 0x14C)) {
        al::PadReplayWrapper* castWrapper = sead::DynamicCast<al::PadReplayWrapper>((sead::ControllerWrapper*)node);
        wrapper = castWrapper ? castWrapper : NULL;
        if (!wrapper) {
            node = field<s32>(node, wrappersOffset + 0x4) - wrappersOffset;
            continue;
        }
        return wrapper;
    }
    wrapper = NULL;
    return wrapper;
}

void al::HitSensorDirector::setHitGroup(al::HitSensor* sensor)
{
    al::SensorHitGroup* hitGroup;
    if (al::isSensorPlayerOnly(sensor)) {
        hitGroup = mPlayerGroup;
    } else if (al::isSensorRide(sensor) != 0) {
        hitGroup = mRideGroup;
    } else if (al::isSensorEye(sensor)) {
        hitGroup = mEyeGroup;
    } else if (al::isSensorSimple(sensor) != 0) {
        hitGroup = mSimpleGroup;
    } else if (al::isSensorMapObj(sensor)) {
        hitGroup = mMapObjGroup;
    } else {
        hitGroup = mCharacterGroup;
    }
    sensor->mHitGroup = hitGroup;
}

al::HitSensor* al::HitSensorKeeper::addSensor(al::LiveActor* actor, const char* name, HitSensorType type, f32 radius, u16 maxSensorNum, sead::Vector3f* followPos, sead::Matrix34f* followMtx, const sead::Vector3f& offset)
{
    al::HitSensor* sensor;
    sensor = new al::HitSensor(actor, name, type, radius, maxSensorNum, followPos, followMtx, offset);
    mSensors[mSensorNum] = sensor;
    mSensorNum++;
    (sensor)->update();
    return sensor;
}

s32 al::getSoundPlayerId(s32 soundId)
{
    al::SoundArchiveAccessor* accessor = sSoundArchiveAccessor;
    return accessor->getSoundPlayerId(soundId);
}
