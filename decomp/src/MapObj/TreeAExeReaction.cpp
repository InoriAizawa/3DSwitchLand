#include "MapObj/TreeAExeReaction.hpp"

#include "Enemy/Karon.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Item/CoinRotateInWater.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/DokanGuide.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/DokanGuideNrvAppear.hpp"
#include "Library/Nerve/DokanGuideNrvEnd.hpp"
#include "Library/Nerve/KaronNrvLava.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeANrvJump.hpp"
#include "Library/Nerve/TreeANrvRollingAttack.hpp"
#include "Library/Nerve/TreeANrvRollingAttackCoin.hpp"
#include "Library/Nerve/TreeANrvShake.hpp"
#include "Library/Nerve/TreeANrvWait.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandJump.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "MapObj/TreeA.hpp"
#include "MapObj/TreeAParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void TreeA::exeReaction()
{
    const char* actionName;
    if (al::isFirstStep(this)) {
        if (!al::isNerve(this, &sTreeANrvRollingAttack)) {
            if (al::isNerve(this, &sTreeANrvJump)) {
                actionName = "Jump";
            } else {
                if (!al::isNerve(this, &sTreeANrvShake)) goto L14;
                actionName = "Shake";
            }
        } else {
            if (mCoinNum > 0 && mAppearedCoinNum == 0) {
                al::setNerve(this, &sTreeANrvRollingAttackCoin);
                return;
            }
            actionName = "RollingAttack";
        }
        if (actionName) al::tryStartAction(this, actionName);
    }
L14:;
    if (!al::isActionEnd(this)) return;
    al::setNerve(this, &sTreeANrvWait);
}

void Karon::updateVelocity()
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (al::isNerve(this, &sKaronNrvLava)) {
        vector5.setMul(al::getGravity(this), 0.05f);
        vector6 = vector5;
        al::addVelocity(this, vector6);
        al::scaleVelocity(this, 0.96f);
        return;
    }
    if (!al::isOnGround(this, 0)) {
        vector.setMul(al::getGravity(this), 2.4f);
        vector2 = vector;
        al::addVelocity(this, vector2);
        al::scaleVelocity(this, 0.96f);
        return;
    }
    vector3.setMul(al::getGravity(this), 0.5f);
    vector4 = vector3;
    al::addVelocity(this, vector4);
    al::scaleVelocity(this, 0.8f);
}

void DokanGuide::tryAppear()
{
    if (!rp::tryAppear(this) && !al::isNerve((al::LiveActor*)this, &sDokanGuideNrvEnd)) return;
    al::setNerve((al::LiveActor*)this, &sDokanGuideNrvAppear);
}

void rp::updateCoinRotateInWater(al::LiveActor* actor, const sead::Quatf& startQuat, f32 addDegree)
{
    al::setQuatRotatedYDirDegree(actor, startQuat, rp::getCoinRotateYInWater() + addDegree);
}

bool rp::tryAppearCountUpCoinAtStep7(al::LiveActor* actor)
{
    bool isAppeared = al::isStep(actor, 7);
    if (isAppeared) {
        rp::appearCountUpCoinAbove(actor, al::getTrans(actor));
        isAppeared = true;
    }
    return isAppeared;
}

u32 nw::ut::convertColorToRGBA8(const sead::Color4f& color)
{
    f32 r = color.r;
    if (r > 1.0f) {
        r = 1.0f;
    } else if (r < 0.0f) {
        r = 0.0f;
    }
    f32 g = color.g;
    s32 red = (u8)toUInt(0.5f + r * 255.0f);
    if (g > 1.0f) {
        g = 1.0f;
    } else if (g < 0.0f) {
        g = 0.0f;
    }
    f32 b = color.b;
    s32 green = (u8)toUInt(0.5f + g * 255.0f);
    if (b > 1.0f) {
        b = 1.0f;
    } else if (b < 0.0f) {
        b = 0.0f;
    }
    f32 a = color.a;
    s32 blue = (u8)toUInt(0.5f + b * 255.0f);
    if (a > 1.0f) {
        a = 1.0f;
    } else if (a < 0.0f) {
        a = 0.0f;
    }
    return toUInt(0.5f + a * 255.0f) << 0x18 | blue << 16 | green << 8 | red;
}
