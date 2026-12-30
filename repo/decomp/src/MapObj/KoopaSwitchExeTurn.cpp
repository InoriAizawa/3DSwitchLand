#include "Boss/KoopaCameras.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaSwitchNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void KoopaSwitch::exeTurn()
{
    s32 vectors[12];
    PlayerBindPuppet* puppet = mPuppet;
    if (puppet) {
        sead::Vector3f* vector3f = &rp::getPuppetFront(puppet);
        s32 x5 = bits(vector3f->x);
        s32 y = bits(vector3f->y);
        field<s32>(vectors, 0x8) = bits(vector3f->z);
        field<s32>(vectors, 0x0) = x5;
        field<s32>(vectors, 0x4) = y;
        if (!mIsLast) {
            al::calcSideDir((sead::Vector3f*)((s32)vectors + 0xC), this);
        } else {
            al::calcFrontDir((sead::Vector3f*)((s32)vectors + 0xC), this);
        }
        f32 x14 = -field<f32>(vectors, 0xC);
        f32 x15 = -field<f32>(vectors, 0x14);
        f32 x16 = -field<f32>(vectors, 0x10);
        field<f32>(vectors, 0xC) = x14;
        field<f32>(vectors, 0x10) = x16;
        field<f32>(vectors, 0x14) = x15;
        if (al::isReverseDirection(*(sead::Vector3f*)vectors, *(sead::Vector3f*)((s32)vectors + 0xC), 0.01f)) {
            if (!mIsLast) {
                al::calcFrontDir((sead::Vector3f*)((s32)vectors + 0xC), this);
            } else {
                al::calcSideDir((sead::Vector3f*)((s32)vectors + 0xC), this);
            }
        }
        if (al::isFirstStep(this)) {
            f32 turnCos = x14 * field<f32>(vectors, 0x0) + x16 * field<f32>(vectors, 0x4) + x15 * field<f32>(vectors, 0x8);
            if (turnCos < -1.0f) {
                turnCos = -1.0f;
            } else if (turnCos > 1.0f) {
                turnCos = 1.0f;
            }
            mTurnSpeed = acosF(turnCos) * 57.295776f * 0.1f;
            crossProduct((sead::Vector3f*)((s32)vectors + 0x18), (sead::Vector3f*)((s32)vectors + 0xC), (sead::Vector3f*)vectors);
            if (!(field<f32>(vectors, 0x1C) > 0.0f)) {
                rp::startPuppetAction(mPuppet, sead::SafeString("TurnSwitchL"));
            } else {
                rp::startPuppetAction(mPuppet, sead::SafeString("TurnSwitchR"));
            }
        }
        al::rotateVecToVec((sead::Vector3f*)((s32)vectors + 0x24), (sead::Vector3f*)vectors, (sead::Vector3f*)((s32)vectors + 0xC), mTurnSpeed);
        rp::setPuppetFront(mPuppet, *(sead::Vector3f*)((s32)vectors + 0x24));
        if (rp::isPuppetActionEnd(mPuppet)) al::setNerve(this, &sKoopaSwitchNrvEnd);
    }
}
