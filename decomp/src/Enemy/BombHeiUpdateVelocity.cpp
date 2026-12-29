#include "Enemy/BombHeiUpdateVelocity.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/GessoUpdateVelocity.hpp"
#include "Enemy/Wanwan.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/BombHeiNrvFall.hpp"
#include "Library/Nerve/BombHeiNrvKicked.hpp"
#include "Library/Nerve/BombHeiNrvThrow.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void BombHei::updateVelocity()
{
    f32 x22;
    f32 x5;
    if (al::isOnGround(this, 0)) {
        x5 = 0.5f;
    } else if (al::isNerve(this, &sBombHeiNrvFall)) {
        x5 = 2.4f;
    } else if (al::isNerve(this, &sBombHeiNrvKicked)) {
        x5 = 6.0f;
    } else if (al::isNerve(this, &sBombHeiNrvThrow)) {
        x5 = 2.0f;
    } else {
        x5 = 6.4f;
    }
    if (al::isOnGround(this, 0)) {
        x22 = 0.4f;
    } else {
        x22 = 0.998f;
        if (!al::isNerve(this, &sBombHeiNrvKicked)) al::isNerve(this, &sBombHeiNrvThrow);
    }
    al::addVelocityToGravity(this, x5);
    al::scaleVelocity(this, x22);
}

// Lets the links lie on the ground, or puts them in a row, swinging, while the chain is tight.
void Wanwan::updateChain(bool isSwing)
{
    sead::Vector3f sideOffset;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f rootPos;
    sead::Vector3f toRoot;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f endPos;
    sead::Vector3f vector7;
    sead::Vector3f toChain;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f sideDir;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    al::calcTransOffsetFront(&endPos, this, -81.0f);
    f32 x5 = endPos.x - mRootTrans.x;
    f32 x6 = endPos.y - mRootTrans.y;
    f32 x7 = endPos.z - mRootTrans.z;
    s32 actorNum = mChainGroup->mActorNum;
    if (!(20.0f + (f32)actorNum * 45.0f + 20.0f < __builtin_sqrtf(x5 * x5 + x6 * x6 + x7 * x7))) {
        mChainSwingFrame = 0;
        for (s32 v3 = 0; v3 < actorNum; v3++) {
            al::LiveActor* actors = mChainGroup->mActors[v3];
            f32* p = &al::getTransPtr(actors)->y;
            *p -= 5.0f;
            sead::Vector3f* vector3f = &al::getTrans(actors);
            if (vector3f->y < mRootTrans.y + 20.0f) al::getTransPtr(actors)->y = mRootTrans.y + 20.0f;
        }
        s32 i = 0;
        if (actorNum > 0) {
            for (;;) {
                f32 nextLinkLength = 20.0f;
                for (;;) {
                    f32 linkLength = nextLinkLength;
                    al::LiveActor* actors2 = mChainGroup->mActors[i];
                    vector7.setSub(al::getTrans(actors2), endPos);
                    f32 x14 = vector7.x;
                    y = vector7.y;
                    z = vector7.z;
                    toChain.x = x14;
                    toChain.y = y;
                    toChain.z = z;
                    f32 distance = __builtin_sqrtf(x14 * x14 + y * y + z * z);
                    if (distance <= linkLength) return;
                    vector3.setMul(toChain, linkLength);
                    vector6 = vector3;
                    vector9.setDiv(vector6, distance);
                    vector4 = vector9;
                    vector12.setAdd(endPos, vector4);
                    vector5 = vector12;
                    al::setTrans(actors2, vector5);
                    sead::Vector3f* vector3f2 = &al::getTrans(actors2);
                    endPos.x = vector3f2->x;
                    endPos.y = vector3f2->y;
                    endPos.z = vector3f2->z;
                    sead::Vector3f* vector3f3 = &al::getTrans(actors2);
                    if (mRootTrans.y + 20.0f > vector3f3->y) al::getTransPtr(actors2)->y = mRootTrans.y + 20.0f;
                    i++;
                    if (i >= actorNum) return;
                    if (i == 0) break;
                    nextLinkLength = 45.0f;
                }
            }
        }
    } else {
        al::calcSideDir(&sideDir, this);
        s32 v8 = mChainSwingFrame + 1;
        mChainSwingFrame = v8;
        f32 swingSize = al::lerpValue(al::calcSmoothRate(al::normalize((f32)v8, 0.0f, 30.0f)), 20.0f, 0.0f);
        f32 swingUp = cosF(al::modf((f32)mChainSwingFrame * 72.0f + 360.0f, 360.0f) * 0.017453292f) * swingSize;
        f32 swingSin = sinF(al::modf((f32)mChainSwingFrame * 72.0f + 360.0f, 360.0f) * 0.017453292f);
        f32 y2 = mRootTrans.y;
        f32 z2 = mRootTrans.z;
        f32 swingSide = swingSin * swingSize;
        rootPos.x = mRootTrans.x;
        rootPos.y = y2;
        rootPos.z = z2;
        rootPos.y = y2 + 20.0f;
        vector11.setSub(rootPos, endPos);
        toRoot = vector11;
        for (s32 j = 0; j < actorNum; j++) {
            al::LiveActor* actors3 = mChainGroup->mActors[j];
            f32 rate = (20.0f + (f32)j * 45.0f) / (20.0f + 20.0f + (f32)actorNum * 45.0f);
            vector14.setMul(toRoot, rate);
            f32 y3 = vector14.y;
            f32 z3 = vector14.z;
            vector10.x = vector14.x;
            vector10.y = y3;
            vector10.z = z3;
            vector15.setAdd(endPos, vector10);
            f32 y4 = vector15.y;
            f32 z4 = vector15.z;
            vector13.x = vector15.x;
            vector13.y = y4;
            vector13.z = z4;
            al::setTrans(actors3, vector13);
            if (swingSize > 0.0f && isSwing) {
                f32 centerRate = rate * 2.0f - 1.0f;
                f32 swingRate = 1.0f - centerRate * centerRate;
                vector.setMul(sideDir, swingSide);
                vector2 = vector;
                vector8.setMul(vector2, swingRate);
                sideOffset = vector8;
                sead::Vector3f* vector3f4 = al::getTransPtr(actors3);
                vector3f4->setAdd(*vector3f4, sideOffset);
                f32* p2 = &al::getTransPtr(actors3)->y;
                *p2 = *p2 + swingUp * swingRate;
            }
            sead::Vector3f* vector3f5 = &al::getTrans(actors3);
            if (vector3f5->y < mRootTrans.y + 20.0f) al::getTransPtr(actors3)->y = mRootTrans.y + 20.0f;
        }
    }
}

f32 al::calcNerveUpDownValue(al::IUseNerve* user, s32 upStep, s32 keepStep, s32 downStep, f32 value)
{
    f32 x;
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    s32 step = nerveKeeper->mStep;
    if (step > upStep) {
        if (step > upStep + keepStep) return al::lerpValue(al::easeIn(al::calcNerveRate(user, upStep + keepStep, upStep + keepStep + downStep)), value, 0.0f);
        x = value;
    } else {
        x = al::easeByRate(al::calcNerveRate(user, upStep)) * value;
    }
    return x;
}

bool al::isMsg10(u32 msg)
{
    return (s32)msg == 0xA ? 1 : 0;
}
