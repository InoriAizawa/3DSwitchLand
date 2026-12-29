#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppearPopUpForward.hpp"
#include "Item/ItemType.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/GrassMike.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Npc/Kinopio.hpp"
#include "Types.hpp"

// The item pops out to the front, turned by a quarter turn for each step of mItemDirIndex.
void GrassMike::appearItem()
{
    sead::Vector3f itemPosWork;
    sead::Vector3f dirWork;
    sead::Vector3f dirOffset;
    sead::Vector3f itemBaseTrans;
    sead::Quatf itemQuat;
    sead::Vector3f offset;
    sead::Vector3f itemPos;
    sead::Vector3f upDir;
    sead::Vector3f itemDir;
    sead::Vector3f transWork;
    s32 itemType;
    if (mItemIndex != 0) {
        offset.x = 0.0f;
        offset.y = 10.0f;
        offset.z = 0.0f;
        al::calcUpDir(&upDir, this);
        al::makeQuatUpFront(&itemQuat, upDir, mFrontDir);
        s32 itemDirIndex = mItemDirIndex;
        if (itemDirIndex >= 1) {
            al::rotateQuatYDirDegree(&itemQuat, itemQuat, (f32)itemDirIndex * 90.0f);
            al::calcFrontDirByQuat(&itemDir, itemQuat);
        }
        s32 itemIndex = mItemIndex;
        transWork.setAdd(al::getTrans(this), offset);
        itemBaseTrans = transWork;
        dirWork.setMul(itemDir, itemIndex != 9 && itemIndex != 0xA && itemIndex != 0xB ? 100.0f : 200.0f);
        dirOffset = dirWork;
        itemPosWork.setAdd(itemBaseTrans, dirOffset);
        itemPos = itemPosWork;
        switch (mItemIndex) {
        case 0:
            itemType = 0;
            break;
        case 1:
            itemType = 0xB;
            break;
        case 2:
            itemType = 0xF;
            break;
        case 3:
            itemType = 0x11;
            break;
        case 4:
            itemType = 0x17;
            break;
        case 5:
            itemType = 0x18;
            break;
        case 6:
            itemType = 0x15;
            break;
        case 7:
            itemType = 0x14;
            break;
        case 8:
            itemType = 0xD;
            break;
        case 9:
            itemType = 0xE;
            break;
        case 10:
            itemType = 0xC;
            break;
        case 11:
            itemType = 0x19;
            break;
        default:
            itemType = -1;
            break;
        }
        if (itemType > 0) {
            rp::appearItemPopUpForward((ItemType)itemType, this, itemPos, itemQuat);
            rp::startItemAppearSe((ItemType)itemType, this);
            al::startHitReaction(this, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
        }
        mItemIndex = 0;
    }
}
