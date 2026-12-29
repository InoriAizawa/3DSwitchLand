#include "MapObj/PicketItem.hpp"

#include "Enemy/GamaguchiKun.hpp"
#include "Item/ItemAppearKinokoSuperOrLeafPopUpAbove.hpp"
#include "Item/ItemAppearPopCoinThree.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/Picket.hpp"
#include "MapObj/PicketItem.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void Picket::appearItem()
{
    sead::Vector3f upDir;
    PicketItem item = mItem;
    if (item == cPicketItem_Coin) {
        sead::Vector3f* vector3f = &al::getGravity(this);
        f32 x5 = -vector3f->y;
        f32 x6 = -vector3f->z;
        upDir.x = -vector3f->x;
        upDir.y = x5;
        upDir.z = x6;
        rp::appearPopCoin(this, mInitTrans, upDir, false);
        return;
    }
    if (item == cPicketItem_Coin3) {
        rp::appearPopCoinThree(this, mInitTrans);
        return;
    }
    if (item == cPicketItem_SuperLeaf) {
        rp::appearItemKinokoSuperOrLeafPopUpAbove(this, mInitTrans, al::getQuat(this));
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyItemAppearLight");
    }
}
