#include "Boss/KoopaStateJumpSuper.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CollapseMapParts::exeBreak()
{
    s32 b40[11];
    bool v16;
    if (al::isFirstStep(this) && mIsExistBreak) al::tryStartAction(this, "Break");
    al::addVelocityToGravity(this, 1.0f);
    al::scaleVelocity(this, 0.9f);
    if (!mIsExistBreak) {
        f32 shake = sinF(al::calcNerveValue(this, 0x1E, 0.0f, 62.831856f)) * 6.0f;
        sead::Vector3f* vector3f = &al::getTrans(this);
        ((sead::Vector3f*)((s32)b40 + 32))->setMul(sead::Vector3f::ex, shake);
        copy<3>(b40, (void*)((s32)b40 + 32));
        ((sead::Vector3f*)((s32)b40 + 32))->setAdd(*vector3f, *(sead::Vector3f*)b40);
        copy<3>((void*)((s32)b40 + 0xC), (void*)((s32)b40 + 32));
        al::setTrans(this, *(sead::Vector3f*)((s32)b40 + 0xC));
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        ((sead::Vector3f*)((s32)b40 + 0x1C))->setMul(sead::Vector3f::ez, shake);
        copy<3>(b40, (void*)((s32)b40 + 0x1C));
        ((sead::Vector3f*)((s32)b40 + 0x1C))->setAdd(*vector3f2, *(sead::Vector3f*)b40);
        copy<3>((void*)((s32)b40 + 0xC), (void*)((s32)b40 + 0x1C));
        al::setTrans(this, *(sead::Vector3f*)((s32)b40 + 0xC));
    }
    if (!mIsExistBreak) {
        v16 = al::isGreaterEqualStep(this, 0x1E);
    } else {
        v16 = al::isActionEnd(this);
    }
    if (!v16) return;
    al::startHitReactionDisappear(this);
    kill();
}
