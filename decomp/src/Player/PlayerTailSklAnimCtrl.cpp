#include "Player/PlayerTailSklAnimCtrl.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/DossunTailParts.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Player/PlayerDecoration.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Types.hpp"

extern s32 data_003F1C84;

void PlayerTailSklAnimCtrl::updateByPlayerAnim()
{
    const char* waitActionName;
    const char* playerAnimName = al::getPlayingSklAnimName(mPlayerModel, 0);
    if (!playerAnimName) {
        waitActionName = mWaitActionName;
        if (!waitActionName || mPlayingActionName == waitActionName) goto L2A;
    } else {
        const char* playingActionName = mPlayingActionName;
        if (playingActionName && al::isEqualString(playerAnimName, playingActionName)) goto L2C;
        if (al::isExistAction(mTail, playerAnimName)) {
            al::tryStartAction(mTail, playerAnimName);
            mPlayingActionName = playerAnimName;
            goto L2C;
        }
        waitActionName = mWaitActionName;
        if (!waitActionName || mPlayingActionName == waitActionName) goto L2A;
    }
    al::tryStartAction(mTail, waitActionName);
L2A:;
    mPlayingActionName = mWaitActionName;
L2C:;
    if (mPlayingActionName == mWaitActionName) return;
    f32 frame = al::getSklAnimFrame(mPlayerModel, 0);
    al::setSklAnimFrame(mTail, 0, frame);
    f32 frameRate = al::getSklAnimFrameRate(mPlayerModel, 0);
    al::setSklAnimFrameRate(mTail, 0, frameRate);
}

void PlayerTailSklAnimCtrl::init()
{
    const char* waitActionName = mWaitActionName;
    if (!waitActionName) return;
    al::tryStartAction(mTail, waitActionName);
}

void PlayerTailSklAnimCtrl::update()
{
    if ((!al::isActionPlaying(mPlayerModel, "Move") && !al::isActionPlaying(mPlayerModel, "LuigiMove")) || (al::getSklAnimBlendWeight(mPlayerModel, 2) < 0.8f && al::getSklAnimBlendWeight(mPlayerModel, 4) < 0.1f)) {
        updateByPlayerAnim();
        return;
    }
    if (!al::isEqualString(al::getPlayingSklAnimName(mTail, 0), (const char*)data_003F1C84)) al::tryStartAction(mTail, (const char*)data_003F1C84);
    f32 frame = al::getSklAnimFrame(mPlayerModel, 2);
    al::setSklAnimFrame(mTail, 0, frame);
    f32 frameRate = al::getSklAnimFrameRate(mPlayerModel, 2);
    al::setSklAnimFrameRate(mTail, 0, frameRate);
    mPlayingActionName = (const char*)data_003F1C84;
}

PlayerTailSklAnimCtrl::PlayerTailSklAnimCtrl(PlayerDecoration* tail, PlayerModel* playerModel, const char* waitActionName)
{
    mTail = tail;
    mPlayerModel = playerModel;
    mWaitActionName = waitActionName;
    mPlayingActionName = waitActionName;
}

f32 al::getSklAnimBlendWeight(al::LiveActor* actor, s32 index)
{
    return actor->mModelKeeper->mModelCtr->mSklAnim->getBlendWeight(index);
}
