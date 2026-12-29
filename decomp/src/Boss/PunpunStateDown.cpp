#include "Boss/PunpunStateDown.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateDownAction.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunNrvBattle.hpp"
#include "Library/Nerve/PunpunStateDownNrvDown.hpp"
#include "Library/Nerve/PunpunStateDownNrvPressDown.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D0618[];
extern u8 data_003D0A68[];

PunpunStateDown::PunpunStateDown(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    mActor = actor;
    mParam = NULL;
    void* downParam = operator new(4);
    if (downParam) {
        void* p2 = downParam;
        downParam = p2;
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(actor, "\203\137\203\105\203\223\214\343\202\314\212\324" /* ダウン後の間 */);
    }
    mParam = (PunpunStateDownParam*)downParam;
    rp::initItemPopCoin(actor, info, 0xA);
    initNerve(&sPunpunStateDownNrvDown, 4);
    void* pressDownState = operator new(16);
    if (pressDownState) {
        new (pressDownState) EnemyStateDownAction(mActor);
        field<s32>(pressDownState, 0x0) = (s32)data_003D0A68;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)pressDownState, &sPunpunStateDownNrvPressDown, "[state]\203\166\203\214\203\130\203\137\203\105\203\223" /* [state]プレスダウン */);
    void* downState = operator new(16);
    if (downState) {
        new (downState) EnemyStateDownAction(mActor);
        field<s32>(downState, 0x0) = (s32)data_003D0618;
    }
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)downState, &sPunpunStateDownNrvDown, "[state]\202\307\202\302\202\251\202\352\203\137\203\105\203\223" /* [state]どつかれダウン */);
}

void PunpunStateDown::appear()
{
    mIsDead = false;
    sead::Vector3f* cameraPos = al::getSceneCameraPos();
    al::faceToTarget(mActor, *cameraPos);
    al::setVelocityZero(mActor);
    al::offCollide(mActor);
}
