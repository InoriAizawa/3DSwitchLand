#include "Library/Sead/HeapCurrent.hpp"
#include "Player/PlayerFireBallCreator.hpp"
#include "Player/PlayerFireBall_60.hpp"
#include "Player/PlayerThrowObjPool.hpp"
#include "Types.hpp"

void PlayerThrowObjPool::throwObj()
{
    s32 i = 0;
    if (mObjNum != 0) {
        for (;;) {
            PlayerFireBall_60* objs = mObjs[i];
            if (objs->isDead()) break;
            i++;
            if ((u32)mObjNum <= (u32)i) return;
        }
        PlayerFireBall_60* objs2 = mObjs[i];
        if (objs2) objs2->shoot();
    }
}

PlayerThrowObjPool::PlayerThrowObjPool(s32 objNum, PlayerFireBallCreator* creator)
{
    mObjs = NULL;
    mObjNum = objNum;
    mObjs = (PlayerFireBall_60**)operator new[](objNum << 2);
    for (s32 i = 0; (u32)objNum > (u32)i; i++) {
        mObjs[i] = (PlayerFireBall_60*)creator->create();
    }
}

bool PlayerThrowObjPool::isEnableThrow()
{
    s32 i = 0;
    if (mObjNum != 0) {
        for (;;) {
            PlayerFireBall_60* objs = mObjs[i];
            if (objs->isDead()) break;
            i++;
            if ((u32)mObjNum <= (u32)i) return false;
        }
        return true;
    }
    return false;
}
