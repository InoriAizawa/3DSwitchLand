#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/BlockStateRoulette.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/RouletteItem.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Types.hpp"

void BlockStateRoulette::exeRoulette()
{
    al::PartsModel* itemModels = mItemModels[mItem];
    if ((al::getNerveStep((al::IUseNerve*)this) + 1 & 3) == 0) {
        s32 item = mItem;
        s32 i = 0;
        for (;;) {
            item = modi(item + 6, 5);
            if (mItemModels[item]) break;
            i++;
            if (i >= 5) {
                item = 0;
                break;
            }
        }
        al::showModel(mItemModels[item]);
        al::IUseAudioKeeper* actor = (al::IUseAudioKeeper*)(void*)mActor;
        if (actor) actor = (al::IUseAudioKeeper*)((u8*)actor + 0x8);
        al::Se* se = al::startSeByName(actor, "SeOjRouletteShuffle");
        al::setSeParam(se, 0, (s16)mShuffleSeIndex);
        s32 v6 = mShuffleSeIndex + 1;
        mShuffleSeIndex = v6;
        if (v6 > 2) mShuffleSeIndex = 0;
    }
    if (al::isIntervalStep((al::IUseNerve*)this, 4)) {
        if (!itemModels->mFlags.mIsHideModel) al::hideModel(itemModels);
        s32 item2 = mItem;
        s32 j = 0;
        for (;;) {
            item2 = modi(item2 + 6, 5);
            if (!mItemModels[item2]) {
                j++;
                if (j < 5) continue;
                break;
            }
        L46:;
            mItem = (RouletteItem)item2;
            goto L47;
        }
        item2 = 0;
        goto L46;
    }
L47:;
    al::IUseAudioKeeper* actor2 = (al::IUseAudioKeeper*)(void*)mActor;
    if (actor2) actor2 = (al::IUseAudioKeeper*)((u8*)actor2 + 0x8);
    al::holdSeByName(actor2, "SeOjLvRouletteShuffle", 2);
}
