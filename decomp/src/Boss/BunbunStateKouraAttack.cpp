#include "Boss/BunbunStateKouraAttackParts.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunKouraAttackParam.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BunbunStateKouraAttackNrvChangeShell.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void BunbunStateKouraAttackNrvChangeShell::execute(al::NerveKeeper* a1)
{
    ((BunbunStateKouraAttack*)a1->mHost)->exeChangeShell();
}

void BunbunStateKouraAttack::kill()
{
    mIsDead = true;
    al::setNerve((al::LiveActor*)this, &sBunbunStateKouraAttackNrvChangeShell);
}

void BunbunStateKouraAttack::appear()
{
    mTrampleInterval = 0;
    mTailAttackInterval = 0;
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sBunbunStateKouraAttackNrvChangeShell);
}

void BunbunStateKouraAttack::control()
{
    s32 trampleInterval = mTrampleInterval;
    s32 interval = 0;
    if (trampleInterval > 0) {
        mTrampleInterval = trampleInterval - 1;
    } else {
        mTrampleInterval = interval;
    }
    s32 tailAttackInterval = mTailAttackInterval;
    if (tailAttackInterval > 0) interval = tailAttackInterval - 1;
    mTailAttackInterval = interval;
}

BunbunStateKouraAttack::BunbunStateKouraAttack(al::LiveActor* bunbun, al::LiveActorGroup* damageTracks)
{
    mBunbun = (Bunbun*)bunbun;
    mShell = NULL;
    mDamageTracks = damageTracks;
    mColliderRadius = 0.0f;
    mColliderOffsetY = 0.0f;
    mParam = NULL;
    mTrampleInterval = 0;
    mTailAttackInterval = 0;
    mShell = al::getSubActor(bunbun, "Shell");
    void* param = operator new(0x18);
    if (param) {
        void* p2 = param;
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(bunbun, "[\203\122\203\105\203\211\203\101\203\136\203\142\203\116]\215\125\214\202\216\236\212\324" /* [コウラアタック]攻撃時間 */);
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(bunbun, "[\203\122\203\105\203\211\203\101\203\136\203\142\203\116]\214\270\221\254\216\236\212\324" /* [コウラアタック]減速時間 */);
        field<s32>(p2, 0x8) = (s32)al::getActorParam(bunbun, "[\203\122\203\105\203\211\203\101\203\136\203\142\203\116]\227\134\222\233" /* [コウラアタック]予兆 */);
        field<s32>(p2, 0xC) = (s32)al::getActorParam(bunbun, "[\203\122\203\105\203\211\203\101\203\136\203\142\203\116]\215\125\214\202" /* [コウラアタック]攻撃 */);
        field<s32>(p2, 0x10) = (s32)al::getActorParam(bunbun, "[\203\122\203\105\203\211\203\101\203\136\203\142\203\116]\214\270\221\254" /* [コウラアタック]減速 */);
        param = p2;
        field<s32>(p2, 0x14) = (s32)al::getActorParam(bunbun, "[\221\123\221\314]\222\342\216\176" /* [全体]停止 */);
    }
    mParam = (BunbunKouraAttackParam*)param;
    initNerve(&sBunbunStateKouraAttackNrvChangeShell, 0);
}
