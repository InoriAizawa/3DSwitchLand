#include "Library/HitSensor/HitSensorJointMtx.hpp"

#include "Enemy/HitSensor.hpp"
#include "Layout/CounterWorld.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::setHitSensorJointMtx(al::LiveActor* actor, const char* sensorName, const char* jointName)
{
    al::HitSensor* hitSensor = actor->mHitSensorKeeper->getSensor(sensorName);
    hitSensor->setFollowMtxPtr(al::getJointMtxPtr(actor, jointName));
}

void al::setPaneNumberDigit2(al::LayoutActor* layout, const char* paneName, s32 number, s32 start)
{
    s32 scaledNumber = (s32)(((s64)0x66666667 * number) >> 32);
    s32 minusTens = -((scaledNumber >> 2) - (scaledNumber >> 0x1F));
    sead::WFormatFixedSafeString<4> text(L"%01d", number + minusTens * 0xA);
    const char16* textTop = text.cstr();
    al::setPaneString(layout, sead::SafeString((const char*)field<s32>(paneName, 0x4)), textTop, start);
}

void al::setPaneNumberDigit3(al::LayoutActor* layout, const char* paneName, s32 number, s32 start)
{
    s32 scaledNumber = (s32)(((s64)0x51EB851F * number) >> 32);
    sead::WFormatFixedSafeString<4> text(L"%02d", number + (((scaledNumber >> 5) - (scaledNumber >> 0x1F)) * (-0x19) << 2));
    const char16* textTop = text.cstr();
    al::setPaneString(layout, sead::SafeString((const char*)field<s32>(paneName, 0x4)), textTop, start);
}
