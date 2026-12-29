#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerFireBallCreator.hpp"
#include "Player/PlayerProperty.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* PlayerFireBallCreator::create()
{
    s32 throwObj;
    void* fireBall = operator new(128);
    if (fireBall) {
        new (fireBall) PlayerFireBall("\203\164\203\100\203\103\203\101\203\173\201\133\203\213" /* ファイアボール */, mProperty, mPlayerModel, *mInitInfo);
        if (fireBall) {
            throwObj = (s32)((u8*)fireBall + 0x60);
            return (void*)throwObj;
        }
    }
    throwObj = 0;
    return (void*)throwObj;
}

PlayerFireBallCreator::PlayerFireBallCreator(PlayerProperty* property, al::LiveActor* playerModel, al::ActorInitInfo* info)
{
    mProperty = property;
    mPlayerModel = playerModel;
    mInitInfo = info;
}
