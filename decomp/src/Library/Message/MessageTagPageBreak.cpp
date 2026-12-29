#include "Library/Message/MessageTagPageBreak.hpp"

#include "Enemy/BombHei.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageProject.hpp"
#include "Library/Message/MessageSystemAccess.hpp"
#include "Library/Message/MessageTagProcessor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Message/MessageTag.hpp"
#include "Player/PlayerCollisionContact.hpp"
#include "Types.hpp"

bool al::MessageTag::isPageBreak()
{
    s32 result;
    u16 group = mData->mGroup;
    const char* groupName = al::getMessageSystem()->mProject->getTagGroupName(group);
    if (groupName && al::isEqualString("System", groupName)) {
        al::MessageTagData* data = mData;
        u16 group2 = data->mGroup;
        u16 tag = data->mTag;
        const char* tagName_ = al::getMessageSystem()->mProject->getTagName(group2, tag);
        if (tagName_ && al::isEqualString("PageBreak", tagName_)) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

void PlayerCollisionContact::clear()
{
    mIsCollided = false;
}

void PlayerCollisionContact::update(const sead::Vector3f& normal, al::CollisionParts* collisionParts, s32 floorCode, f32 depth, s32 wallCode, s32 soundCode)
{
    if (!mIsCollided || depth > mDepth) {
        f32 y = normal.y;
        f32 z = normal.z;
        mNormal.x = normal.x;
        mNormal.y = y;
        mNormal.z = z;
        mDepth = depth;
        mCollisionParts = collisionParts;
        mFloorCode = floorCode;
        mWallCode = wallCode;
        mSoundCode = soundCode;
        mIsCollided = true;
    }
}

s32 al::compareAddress(void* a, void* b)
{
    s32 result;
    if (a == b) {
        result = 0;
        if (a >= b) return result;
    } else if (a > b) {
        result = 1;
        return result;
    }
    result = -1;
    return result;
}
