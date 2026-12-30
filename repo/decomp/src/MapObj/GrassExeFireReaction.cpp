#include "Enemy/PooSpanner.hpp"
#include "Item/KickKouraParts.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/GrassItemType.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "System/PhotoDatabase.hpp"
#include "Types.hpp"

void Grass::exeFireReaction()
{
    sead::Vector3f vector;
    s32 v14;
    s32 v15;
    if (al::isFirstStep(this)) {
        al::hideShadow(this);
        al::tryStartAction(this, "FireReaction");
        s32 itemNum = mItemNum;
        if (itemNum > mAppearedItemNum) {
            GrassItemType itemType = mItemType;
            if (itemType == cGrassItemType_Coin) {
                if (itemNum == 1) {
                    rp::appearCountUpCoinAbove(this, 150.0f);
                } else {
                    sead::Vector3f* vector3f = &al::getGravity(this);
                    f32 x21 = -vector3f->y;
                    f32 x22 = -vector3f->z;
                    vector.x = -vector3f->x;
                    vector.y = x21;
                    vector.z = x22;
                    sead::Vector3f* vector3f2 = &al::getTrans(this);
                    rp::appearPopCoinsRandom(this, *vector3f2, vector, mItemNum - mAppearedItemNum, 0.1f, false);
                }
                mAppearedItemNum = mItemNum;
                return;
            }
            if (itemType == cGrassItemType_OneUp) {
                do {
                    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyItemAppearLight");
                    rp::appearOneUpPopUp(this, al::getTrans(this), mInitQuat);
                    v14 = mAppearedItemNum + 1;
                    v15 = mItemNum;
                    mAppearedItemNum = v14;
                } while (v14 < v15);
            }
        }
    }
}
