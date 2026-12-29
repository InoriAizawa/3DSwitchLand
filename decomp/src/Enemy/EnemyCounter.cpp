#include "Enemy/EnemyCounterParts.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/HammerBros.hpp"
#include "Enemy/Hoppun.hpp"
#include "Enemy/IUseEnemyCounter.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/KuriboTailSearch.hpp"
#include "Enemy/PackunFire.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/Teresa.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/EnemyCounterNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyCounter::init(const al::ActorInitInfo& info)
{
    void* enemy;
    s32 v43;
    al::initActorSRT(this, info);
    al::tryGetArg0(&mItemMemberCount, info);
    s32 childNum = al::calcLinkChildNum(info);
    mMemberNum = childNum;
    if (childNum > 0) al::getLinksActorObjectName(info, 0);
    mMembers = (IUseEnemyCounter**)operator new[](mMemberNum << 2);
    s32 i = 0;
    if (mMemberNum > 0) {
        for (;;) {
            const char* objectName = al::getLinksActorObjectName(info, i);
            bool v10 = al::isEqualString(objectName, "TeresaTail");
            if (!v10) {
                bool v12 = al::isEqualString(objectName, "KuriboTail");
                if (v12) {
                    void* p17 = operator new(0xAC);
                    void* p18 = p17;
                    if (p18) new (p17) KuriboTail(objectName);
                    mMembers[i] = p17 ? (IUseEnemyCounter*)((u8*)p17 + 0x60) : NULL;
                    vcall<void>(p17, 0x60, (s32)this);
                    al::initLinksActor((al::LiveActor*)p17, info, i);
                    goto L5C;
                }
                bool v14 = al::isEqualString(objectName, "KuriboTailSearch");
                if (!v14) {
                    bool v16 = al::isEqualString(objectName, "KuriboTailBig");
                    if (!v16) {
                        bool v18 = al::isEqualString(objectName, "PackunFire");
                        if (!v18) {
                            bool v20 = al::isEqualString(objectName, "Hoppun");
                            if (!v20) {
                                bool v22 = al::isEqualString(objectName, "Indy");
                                if (!v22) {
                                    bool v24 = al::isEqualString(objectName, "BoomerangBros");
                                    if (!v24) {
                                        bool v26 = al::isEqualString(objectName, "HammerBros");
                                        if (!v26) break;
                                        void* p3 = operator new(0xA0);
                                        void* p4 = p3;
                                        if (p4) new (p3) HammerBros(objectName);
                                        enemy = p3;
                                        if (enemy) goto L2E;
                                    } else {
                                        void* p6 = operator new(0xA4);
                                        void* p7 = p6;
                                        if (p7) new (p6) BoomerangBros(objectName);
                                        enemy = p6;
                                        if (enemy) goto L2E;
                                    }
                                } else {
                                    void* p8 = operator new(0x7C);
                                    void* p9 = p8;
                                    if (p9) new (p8) Indy(objectName);
                                    enemy = p8;
                                    if (enemy) goto L2E;
                                }
                            } else {
                                enemy = new Hoppun(objectName);
                                if (enemy) goto L2E;
                            }
                        } else {
                            void* p11 = operator new(0x88);
                            void* p12 = p11;
                            if (p12) new (p11) PackunFire(objectName);
                            enemy = p11;
                            if (enemy) goto L2E;
                        }
                    } else {
                        void* p13 = operator new(0xAC);
                        void* p14 = p13;
                        if (p14) new (p13) KuriboTail(objectName);
                        enemy = p13;
                        if (enemy) goto L2E;
                    }
                } else {
                    void* p15 = operator new(0x78);
                    void* p16 = p15;
                    if (p16) new (p15) KuriboTailSearch(objectName);
                    enemy = p15;
                    if (enemy) goto L2E;
                }
            } else {
                void* p19 = operator new(0xB4);
                void* p20 = p19;
                if (p20) new (p19) Teresa(objectName);
                enemy = p19;
                if (enemy) goto L2E;
            }
            v43 = 0;
            goto L31;
        L2E:;
            v43 = (s32)((u8*)enemy + 0x60);
        L31:;
            mMembers[i] = (IUseEnemyCounter*)v43;
            vcall<void>(enemy, 0x60, (s32)this);
            al::initLinksActor((al::LiveActor*)enemy, info, i);
        L5C:;
            i++;
            if (mMemberNum <= i) goto L60;
        }
        makeActorDead();
        return;
    }
L60:;
    al::initExecutorEnemyMovement(this, info);
    al::initNerve(this, &sEnemyCounterNrvWait, 0);
    makeActorAppeared();
}

EnemyCounter::EnemyCounter(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMemberNum = 0;
    mMembers = NULL;
    mItemMemberCount = 2;
    mIsItemMemberNext = false;
}

void EnemyCounterNrvWait::execute(al::NerveKeeper* a1)
{
    s32 memberNum;
    s32 deadNum = 0;
    EnemyCounter* host = (EnemyCounter*)a1->mHost;
    s32 index = deadNum;
    if (host->mMemberNum > 0) {
        do {
            IUseEnemyCounter* member = host->mMembers[index];
            bool isDead = member->isEnemyDead();
            memberNum = host->mMemberNum;
            if (isDead) deadNum++;
            index++;
        } while (memberNum > index);
    }
    host->mIsItemMemberNext = host->mItemMemberCount - 1 == deadNum ? 1 : 0;
    if (host->mMemberNum - 1 != deadNum) return;
    host->kill();
}
