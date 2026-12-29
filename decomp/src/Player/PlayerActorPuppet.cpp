#include "Player/PlayerActorPuppet.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerStatue.hpp"
#include "Types.hpp"

bool PlayerActor::startPuppet()
{
    s32 isStarted;
    if (mIsPuppet) {
        isStarted = 0;
    } else {
        cancelBind();
        mIsPuppet = true;
        PlayerStatue* statue = mStatue;
        statue->kill();
        PlayerEffect* effect = mEffect;
        if (effect->isAlive("FallSplash")) {
            PlayerEffect* effect2 = mEffect;
            effect2->tryDelete("FallSplash");
        }
        mMoveEffect->deleteEffect();
        copyMatrix(&mParts->mProperty->mModelLocalMtx, &sIdentityMatrix34);
        isStarted = 1;
    }
    return isStarted;
}
