#include "Library/Rail/RailRiderNearest.hpp"

#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageSystemAccess.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Math/Vector.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void al::RailRider::moveToNearestRail(const sead::Vector3f& pos)
{
    f32 nearestCoord = mRail->calcNearestCoord(pos, 20.0f);
    mCoord = nearestCoord;
    f32 coord = mRail->normalizeLength(nearestCoord);
    mCoord = coord;
    mRail->calcPosDir(&mPosition, &mDirection, coord);
}

bool nn::applet::isPowerButtonPressed()
{
    return sIsPowerButtonPressed;
}

bool nn::applet::isHomeButtonPressed()
{
    s32 isPressed;
    if (!sIsWakeupToJumpHome) {
        isPressed = sPendingHomeButtonState;
        if (isPressed == 0) return isPressed;
    }
    isPressed = 1;
    return isPressed;
}

al::MessageHolder* rp::getSystemMessage(const char* messageName)
{
    return al::getMessageSystem()->findSystemMessage(messageName);
}
