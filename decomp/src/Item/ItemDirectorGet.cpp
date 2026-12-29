#include "Item/ItemDirectorGet.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Item/AssistItem.hpp"
#include "Item/AssistItemPool.hpp"
#include "Item/BoomerangFlower.hpp"
#include "Item/BoomerangFlowerPool.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/FireFlower.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemPoolEntry.hpp"
#include "Item/KickKoura.hpp"
#include "Item/KickKouraPool.hpp"
#include "Item/KinokoOneUpFast.hpp"
#include "Item/KinokoPoison.hpp"
#include "Item/KinokoPoisonFast.hpp"
#include "Item/KinokoSuperFast.hpp"
#include "Item/KinokoSuperFastPool.hpp"
#include "Item/PatapataWing.hpp"
#include "Item/PatapataWingPool.hpp"
#include "Item/PoisonFastPool.hpp"
#include "Item/PoisonPool.hpp"
#include "Item/SuperLeaf.hpp"
#include "Item/SuperLeafPool.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Item/SuperLeafSpecialPool.hpp"
#include "Item/SuperStar.hpp"
#include "Item/SuperStarPool.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Message/MessageTagReplacer.hpp"
#include "Player/PlayerFigure.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

void PlayerFigureStatus::changeByItem(const s32& item)
{
    s32 nextFigure;
    s32 itemValue;
    s32 figureBuffer[2];
    s32* figureChanger = unkC;
    field<s32>(figureBuffer, 0x0) = mFigure;
    itemValue = item;
    ((void (*)(s32, s32, s32, s32))field<s32>(*figureChanger, 0x0))((s32)&nextFigure, (s32)figureChanger, (s32)&itemValue, (s32)figureBuffer);
    mNextFigure = (PlayerFigure)nextFigure;
    mChangeState = 3;
}

KickKoura* ItemDirector::getKickKoura(al::LiveActor* actor)
{
    KickKoura* items;
    KickKouraPool* kickKouraPool = mKickKouraPool;
    s32 i = 0;
    s32 entryNum = kickKouraPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? kickKouraPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = kickKouraPool->mEntries[i];
            if (entries) {
                kickKouraPool->mNextItemIndex = (kickKouraPool->mNextItemIndex + 1) % kickKouraPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = kickKouraPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        KickKoura* kickKoura = (u32)itemNum > (u32)j ? kickKouraPool->mItems[j] : NULL;
                        itemNum = kickKouraPool->mItemNum;
                        if (kickKoura->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = kickKouraPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = kickKouraPool->mNextItemIndex;
                if ((u32)kickKouraPool->mItemNum > (u32)nextItemIndex) {
                    items = kickKouraPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

AssistItem* ItemDirector::getAssistItem(al::LiveActor* actor)
{
    AssistItem* items;
    AssistItemPool* assistItemPool = mAssistItemPool;
    s32 i = 0;
    s32 entryNum = assistItemPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? assistItemPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = assistItemPool->mEntries[i];
            if (entries) {
                assistItemPool->mNextItemIndex = (assistItemPool->mNextItemIndex + 1) % assistItemPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = assistItemPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        AssistItem* assistItem = (u32)itemNum > (u32)j ? assistItemPool->mItems[j] : NULL;
                        itemNum = assistItemPool->mItemNum;
                        if (assistItem->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = assistItemPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = assistItemPool->mNextItemIndex;
                if ((u32)assistItemPool->mItemNum > (u32)nextItemIndex) {
                    items = assistItemPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

PatapataWing* ItemDirector::getPatapataWing(al::LiveActor* actor)
{
    PatapataWing* items;
    PatapataWingPool* patapataWingPool = mPatapataWingPool;
    s32 i = 0;
    s32 entryNum = patapataWingPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? patapataWingPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = patapataWingPool->mEntries[i];
            if (entries) {
                patapataWingPool->mNextItemIndex = (patapataWingPool->mNextItemIndex + 1) % patapataWingPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = patapataWingPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        PatapataWing* patapataWing = (u32)itemNum > (u32)j ? patapataWingPool->mItems[j] : NULL;
                        itemNum = patapataWingPool->mItemNum;
                        if (patapataWing->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = patapataWingPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = patapataWingPool->mNextItemIndex;
                if ((u32)patapataWingPool->mItemNum > (u32)nextItemIndex) {
                    items = patapataWingPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

KinokoPoisonFast* ItemDirector::getPoisonFast(al::LiveActor* actor)
{
    KinokoPoisonFast* items;
    PoisonFastPool* poisonFastPool = mPoisonFastPool;
    s32 i = 0;
    s32 entryNum = poisonFastPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? poisonFastPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3B;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = poisonFastPool->mEntries[i];
            if (entries) {
                poisonFastPool->mNextItemIndex = (poisonFastPool->mNextItemIndex + 1) % poisonFastPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = poisonFastPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        KinokoPoisonFast* kinokoPoisonFast = (u32)itemNum > (u32)j ? poisonFastPool->mItems[j] : NULL;
                        itemNum = poisonFastPool->mItemNum;
                        if (kinokoPoisonFast->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L35;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3B;
                    items = poisonFastPool->mItems[j];
                    return items;
                }
            L35:;
                s32 nextItemIndex = poisonFastPool->mNextItemIndex;
                if ((u32)poisonFastPool->mItemNum > (u32)nextItemIndex) {
                    items = poisonFastPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3B:;
    items = NULL;
    return items;
}

KinokoPoison* ItemDirector::getPoison(al::LiveActor* actor)
{
    KinokoPoison* items;
    PoisonPool* poisonPool = mPoisonPool;
    s32 i = 0;
    s32 entryNum = poisonPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? poisonPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = poisonPool->mEntries[i];
            if (entries) {
                poisonPool->mNextItemIndex = (poisonPool->mNextItemIndex + 1) % poisonPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = poisonPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        KinokoPoison* kinokoPoison = (u32)itemNum > (u32)j ? poisonPool->mItems[j] : NULL;
                        itemNum = poisonPool->mItemNum;
                        if (kinokoPoison->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = poisonPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = poisonPool->mNextItemIndex;
                if ((u32)poisonPool->mItemNum > (u32)nextItemIndex) {
                    items = poisonPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

SuperStar* ItemDirector::getSuperStar(al::LiveActor* actor)
{
    SuperStar* items;
    SuperStarPool* superStarPool = mSuperStarPool;
    s32 i = 0;
    s32 entryNum = superStarPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? superStarPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = superStarPool->mEntries[i];
            if (entries) {
                superStarPool->mNextItemIndex = (superStarPool->mNextItemIndex + 1) % superStarPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = superStarPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        SuperStar* superStar = (u32)itemNum > (u32)j ? superStarPool->mItems[j] : NULL;
                        itemNum = superStarPool->mItemNum;
                        if (superStar->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = superStarPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = superStarPool->mNextItemIndex;
                if ((u32)superStarPool->mItemNum > (u32)nextItemIndex) {
                    items = superStarPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

BoomerangFlower* ItemDirector::getBoomerangFlower(al::LiveActor* actor)
{
    BoomerangFlower* items;
    BoomerangFlowerPool* boomerangFlowerPool = mBoomerangFlowerPool;
    s32 i = 0;
    s32 entryNum = boomerangFlowerPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? boomerangFlowerPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = boomerangFlowerPool->mEntries[i];
            if (entries) {
                boomerangFlowerPool->mNextItemIndex = (boomerangFlowerPool->mNextItemIndex + 1) % boomerangFlowerPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = boomerangFlowerPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        BoomerangFlower* boomerangFlower = (u32)itemNum > (u32)j ? boomerangFlowerPool->mItems[j] : NULL;
                        itemNum = boomerangFlowerPool->mItemNum;
                        if (boomerangFlower->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = boomerangFlowerPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = boomerangFlowerPool->mNextItemIndex;
                if ((u32)boomerangFlowerPool->mItemNum > (u32)nextItemIndex) {
                    items = boomerangFlowerPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

SuperLeaf* ItemDirector::getSuperLeaf(al::LiveActor* actor)
{
    SuperLeaf* items;
    SuperLeafPool* superLeafPool = mSuperLeafPool;
    s32 i = 0;
    s32 entryNum = superLeafPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? superLeafPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = superLeafPool->mEntries[i];
            if (entries) {
                superLeafPool->mNextItemIndex = (superLeafPool->mNextItemIndex + 1) % superLeafPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = superLeafPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        SuperLeaf* superLeaf = (u32)itemNum > (u32)j ? superLeafPool->mItems[j] : NULL;
                        itemNum = superLeafPool->mItemNum;
                        if (superLeaf->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = superLeafPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = superLeafPool->mNextItemIndex;
                if ((u32)superLeafPool->mItemNum > (u32)nextItemIndex) {
                    items = superLeafPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

SuperLeafSpecial* ItemDirector::getSuperLeafSpecial(al::LiveActor* actor)
{
    SuperLeafSpecial* items;
    SuperLeafSpecialPool* superLeafSpecialPool = mSuperLeafSpecialPool;
    s32 i = 0;
    s32 entryNum = superLeafSpecialPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? superLeafSpecialPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = superLeafSpecialPool->mEntries[i];
            if (entries) {
                superLeafSpecialPool->mNextItemIndex = (superLeafSpecialPool->mNextItemIndex + 1) % superLeafSpecialPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = superLeafSpecialPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        SuperLeafSpecial* superLeafSpecial = (u32)itemNum > (u32)j ? superLeafSpecialPool->mItems[j] : NULL;
                        itemNum = superLeafSpecialPool->mItemNum;
                        if (superLeafSpecial->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = superLeafSpecialPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = superLeafSpecialPool->mNextItemIndex;
                if ((u32)superLeafSpecialPool->mItemNum > (u32)nextItemIndex) {
                    items = superLeafSpecialPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

FireFlower* ItemDirector::getFireFlower(al::LiveActor* actor)
{
    FireFlower* items;
    FireFlowerPool* fireFlowerPool = mFireFlowerPool;
    s32 i = 0;
    s32 entryNum = fireFlowerPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? fireFlowerPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = fireFlowerPool->mEntries[i];
            if (entries) {
                fireFlowerPool->mNextItemIndex = (fireFlowerPool->mNextItemIndex + 1) % fireFlowerPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = fireFlowerPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        FireFlower* fireFlower = (u32)itemNum > (u32)j ? fireFlowerPool->mItems[j] : NULL;
                        itemNum = fireFlowerPool->mItemNum;
                        if (fireFlower->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = fireFlowerPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = fireFlowerPool->mNextItemIndex;
                if ((u32)fireFlowerPool->mItemNum > (u32)nextItemIndex) {
                    items = fireFlowerPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

KinokoSuperFast* ItemDirector::getKinokoSuperFast(al::LiveActor* actor)
{
    KinokoSuperFast* items;
    KinokoSuperFastPool* kinokoSuperFastPool = mKinokoSuperFastPool;
    s32 i = 0;
    s32 entryNum = kinokoSuperFastPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? kinokoSuperFastPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3B;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = kinokoSuperFastPool->mEntries[i];
            if (entries) {
                kinokoSuperFastPool->mNextItemIndex = (kinokoSuperFastPool->mNextItemIndex + 1) % kinokoSuperFastPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = kinokoSuperFastPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        KinokoSuperFast* kinokoSuperFast = (u32)itemNum > (u32)j ? kinokoSuperFastPool->mItems[j] : NULL;
                        itemNum = kinokoSuperFastPool->mItemNum;
                        if (kinokoSuperFast->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L35;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3B;
                    items = kinokoSuperFastPool->mItems[j];
                    return items;
                }
            L35:;
                s32 nextItemIndex = kinokoSuperFastPool->mNextItemIndex;
                if ((u32)kinokoSuperFastPool->mItemNum > (u32)nextItemIndex) {
                    items = kinokoSuperFastPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3B:;
    items = NULL;
    return items;
}

KinokoOneUpFast* ItemDirector::getOneUpFast(al::LiveActor* actor)
{
    KinokoOneUpFast* items;
    OneUpFastPool* oneUpFastPool = mOneUpFastPool;
    s32 i = 0;
    s32 entryNum = oneUpFastPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? oneUpFastPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3B;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = oneUpFastPool->mEntries[i];
            if (entries) {
                oneUpFastPool->mNextItemIndex = (oneUpFastPool->mNextItemIndex + 1) % oneUpFastPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = oneUpFastPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        KinokoOneUpFast* kinokoOneUpFast = (u32)itemNum > (u32)j ? oneUpFastPool->mItems[j] : NULL;
                        itemNum = oneUpFastPool->mItemNum;
                        if (kinokoOneUpFast->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L35;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3B;
                    items = oneUpFastPool->mItems[j];
                    return items;
                }
            L35:;
                s32 nextItemIndex = oneUpFastPool->mNextItemIndex;
                if ((u32)oneUpFastPool->mItemNum > (u32)nextItemIndex) {
                    items = oneUpFastPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3B:;
    items = NULL;
    return items;
}

void rp::appearPopCoinsRandomVelocity(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& dir, s32 num, f32 speed, f32 range)
{
    sead::Vector3f randomDir;
    sead::Vector3f velocity;
    sead::Vector3f randomVector;
    for (s32 i = 0; i < num; i++) {
        al::getRandomVector(&randomVector, range);
        randomDir.setAdd(dir, randomVector);
        velocity = randomDir;
        if (al::normalizeOrZero(&velocity)) {
            velocity.x = sead::Vector3f::ey.x;
            velocity.y = flt((s32)data_004305D8);
            velocity.z = data_004305DC;
        }
        al::setVecLength(&velocity, speed);
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainPopCoin(actor)) (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor))->appearWithVelocity(trans, velocity, false);
    }
}

s32 copyStringAt(sead::WBufferedSafeString* dst, s32 at, const sead::WSafeString& src, s32 copyLength)
{
    s32 copiedNum = dst->copyAt(at, src, copyLength);
    return copiedNum;
}

s32 replaceMessageTags(MessageTagReplacer* replacer, const char16* buffer, s32 bufferSize, const char16* message, ...)
{
    char16 replacedText[0x20C];
    va_list args;
    va_start(args, message);
    s32 replacedLength = replacer->replaceArgs(replacedText, message, *(s32**)&args);
    va_end(args);
    if (replacedLength >= bufferSize) replacedText[bufferSize - 1] = 0;
    memcpy((void*)buffer, replacedText, (replacedLength << 1) + 2);
    return replacedLength;
}
