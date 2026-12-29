#include "Layout/PaneWorldCourseText.hpp"

#include "Enemy/HitSensor.hpp"
#include "Layout/CounterWorld.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Math/Vector.hpp"
#include "Message/WorldCourseText.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool rp::isMsgTailAttackInHeight(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 isMatch = al::isMsgPlayerTailAttack(msg);
    if (isMatch != 0) {
        sead::Vector3f* otherTrans = &al::getActorTrans(other);
        f32 otherY = otherTrans->y;
        sead::Vector3f* selfTrans = &al::getActorTrans(self);
        f32 heightDiff = otherY - selfTrans->y;
        isMatch = (u32)(s32)(s32)0xC1A00000 > (u32)bits(heightDiff) && 180.0f > heightDiff ? 1 : 0;
    }
    return isMatch;
}

void rp::setPaneWorldCourseText(al::LayoutActor* layout, const char* paneName, const CourseId& courseId)
{
    const char16* text = rp::makeWorldCourseText(courseId, true, true);
    al::setPaneString(layout, sead::SafeString(paneName), text, 0, (u16)al::getStringLength(text));
}
