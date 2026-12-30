#include "Enemy/EnemyStateAirDamage.hpp"
#include "Enemy/EnemyStateAirDamageParam.hpp"
#include "Enemy/EnemyStateAirDie.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/EnemyStateAirDamageNrvStart.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

EnemyStateAirDamage::EnemyStateAirDamage(al::LiveActor* actor)
{
    mActor = actor;
    mParam = NULL;
    void* paramMemory = operator new(0x28);
    if (paramMemory) {
        al::LiveActor* actor2 = mActor;
        void* newParam = paramMemory;
        field<s32>(newParam, 0x0) = (s32)al::getActorParamF32(actor2, "\213\363\222\206\202\305\223\245\202\334\202\352\202\275\216\236\202\314\227\216\211\272\217\144\227\315" /* 空中で踏まれた時の落下重力 */);
        field<s32>(newParam, 0x4) = (s32)al::getActorParamF32(actor2, "\213\363\222\206\202\305\202\324\202\275\202\352\202\275\216\236\202\314\227\216\211\272\217\144\227\315" /* 空中でぶたれた時の落下重力 */);
        field<s32>(newParam, 0x8) = (s32)al::getActorParamF32(actor2, "\213\363\222\206\202\305\223\245\202\334\202\352\202\275\216\236\202\314\213\363\213\103\222\357\215\122" /* 空中で踏まれた時の空気抵抗 */);
        field<s32>(newParam, 0xC) = (s32)al::getActorParamF32(actor2, "\213\363\222\206\202\305\223\245\202\334\202\352\202\275\216\236\202\314\223\245\202\334\202\352\213\255\202\263" /* 空中で踏まれた時の踏まれ強さ */);
        field<s32>(newParam, 0x10) = (s32)al::getActorParamF32(actor2, "\213\363\222\206\202\305\202\324\202\275\202\352\202\275\216\236\202\314\227\216\211\272\213\255\202\263" /* 空中でぶたれた時の落下強さ */);
        field<s32>(newParam, 0x14) = (s32)al::getActorParamF32(actor2, "\213\363\222\206\203\137\203\201\201\133\203\127\203\212\203\157\203\105\203\223\203\150\214\127\220\224:\217\260" /* 空中ダメージリバウンド係数:床 */);
        field<s32>(newParam, 0x18) = (s32)al::getActorParamF32(actor2, "\213\363\222\206\203\137\203\201\201\133\203\127\203\212\203\157\203\105\203\223\203\150\214\127\220\224:\225\307" /* 空中ダメージリバウンド係数:壁 */);
        field<s32>(newParam, 0x1C) = (s32)al::getActorParamF32(actor2, "\213\363\222\206\203\137\203\201\201\133\203\127\203\212\203\157\203\105\203\223\203\150\215\305\217\254\221\254\223\170" /* 空中ダメージリバウンド最小速度 */);
        field<s32>(newParam, 0x20) = (s32)al::getActorParamF32(actor2, "\223\336\227\216\202\326\227\216\202\277\202\351\202\306\202\253\202\314\213\363\213\103\222\357\215\122" /* 奈落へ落ちるときの空気抵抗 */);
        paramMemory = newParam;
        field<s32>(newParam, 0x24) = (s32)al::getActorParamF32(actor2, "\222\156\226\312\202\314\226\200\216\103" /* 地面の摩擦 */);
    }
    mParam = (EnemyStateAirDamageParam*)paramMemory;
    initNerve(&sEnemyStateAirDamageNrvStart, 0);
}
