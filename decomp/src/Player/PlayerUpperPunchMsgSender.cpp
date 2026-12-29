#include "Player/PlayerUpperPunchMsgSender.hpp"

#include "Player/PlayerActionBindEndSwimStand.hpp"
#include "Player/PlayerActionFreeSwim.hpp"
#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerActionSwimStand.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionMsgSender.hpp"
#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerUpperPunchChecker.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 PlayerUpperPunchMsgSender::vf00(PlayerCollisionMsgSender* a1)
{
    bool v3;
    s32 v = unk8;
    if (vcall<s32>(v, 0x0) == 0) {
        v3 = isUpperPunchAction();
        if (!v3) return v3;
    }
    s32 v5 = unk4;
    if (field<f32>(v5, 0x24) * field<f32>(v5, 0x18) + field<f32>(v5, 0x28) * field<f32>(v5, 0x1C) + field<f32>(v5, 0x2C) * field<f32>(v5, 0x20) <= 0.0f) {
        v3 = false;
    } else {
        s32 v6 = unkC;
        v3 = vcall<s32>(v6, 0x30);
        if (v3) {
            ((PlayerTrigger*)bits(unk14))->set(cPlayerCollisionTrigger_Ceiling);
            v3 = a1->sendToCeilingParts(7);
            if (v3) {
                ((PlayerTrigger*)bits(unk14))->set(cPlayerCollisionTrigger_UpperPunch);
                v3 = true;
            }
        }
    }
    return v3;
}

PlayerUpperPunchMsgSender::PlayerUpperPunchMsgSender(PlayerProperty* property, PlayerUpperPunchChecker* upperPunchChecker, PlayerCollision* collision, PlayerActionGraph* actionGraph, PlayerTrigger* trigger)
{
    unk4 = (s32)property;
    unk8 = (s32)upperPunchChecker;
    unkC = (s32)collision;
    unk10 = flt((s32)actionGraph);
    unk14 = flt((s32)trigger);
}

bool PlayerUpperPunchMsgSender::isUpperPunchAction()
{
    s32 v = bits(unk10);
    if (v != 0) {
        PlayerAction* currentAction = ((PlayerActionGraph*)v)->getCurrentAction();
        if (!sead::IsDerivedFrom<PlayerActionSwimStand>(currentAction)) {
            PlayerAction* currentAction2 = ((PlayerActionGraph*)bits(unk10))->getCurrentAction();
            if (!sead::IsDerivedFrom<PlayerActionBindEndSwimStand>(currentAction2)) {
                PlayerAction* currentAction3 = ((PlayerActionGraph*)bits(unk10))->getCurrentAction();
                if (!sead::IsDerivedFrom<PlayerActionFreeSwim>(currentAction3)) return false;
            }
        }
        v = 1;
    }
    return v;
}
