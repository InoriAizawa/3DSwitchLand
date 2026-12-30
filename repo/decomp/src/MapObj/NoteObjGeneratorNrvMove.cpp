#include "Boss/PunpunStateBattleDamage.hpp"
#include "Effect/EffectObjLiftLiner.hpp"
#include "Enemy/DossunTailParts.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/NoteObjGeneratorNrvMoveTypes.hpp"
#include "MapObj/NoteObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void NrvNoteObjGenerator::NoteObjGeneratorNrvMove::execute(al::NerveKeeper* a1)
{
    void* host = a1->mHost;
    s32 appearStep = 0;
    s32 noteIndex = field<s32>(host, 0x70);
    if (noteIndex < field<s32>(field<s32>(host, 0x60), 0xC) - 1) appearStep = toInt(field<f32>(host, 0x6C) / field<f32>(host, 0x68) * (f32)noteIndex);
    if (al::isStep((al::IUseNerve*)host, appearStep)) {
        NoteObj* noteObj = (NoteObj*)field<s32>(field<s32>(field<s32>(host, 0x60), 0x10), field<s32>(host, 0x70) * 4);
        noteObj->appearAt(al::getTrans((al::LiveActor*)host));
        f32 sklAnimFrame = al::getSklAnimFrame((al::LiveActor*)host, 0);
        al::startSklAnim(noteObj, "Wait", 0);
        al::setSklAnimFrame(noteObj, 0, sklAnimFrame);
        f32 mclAnimFrame = al::getMclAnimFrame((al::LiveActor*)host);
        f32 noteMclAnimFrame = mclAnimFrame + (f32)field<s32>(host, 0x70);
        al::startMclAnim(noteObj, "Wait");
        al::setMclAnimFrame(noteObj, noteMclAnimFrame);
        al::startHitReaction((al::LiveActor*)host, "\220\266\220\254" /* 生成 */);
        field<s32>(host, 0x70)++;
    }
    if (!al::isRailReachedEnd((al::LiveActor*)host)) return;
    NoteObj* lastNoteObj = (NoteObj*)field<s32>(field<s32>(field<s32>(host, 0x60), 0x10), field<s32>(host, 0x70) * 4);
    lastNoteObj->appearAt(al::getTrans((al::LiveActor*)host));
    f32 sklAnimFrame2 = al::getSklAnimFrame((al::LiveActor*)host, 0);
    al::startSklAnim(lastNoteObj, "Wait", 0);
    al::setSklAnimFrame(lastNoteObj, 0, sklAnimFrame2);
    f32 mclAnimFrame2 = al::getMclAnimFrame((al::LiveActor*)host);
    f32 lastNoteMclAnimFrame = mclAnimFrame2 + (f32)field<s32>(host, 0x70);
    al::startMclAnim(lastNoteObj, "Wait");
    al::setMclAnimFrame(lastNoteObj, lastNoteMclAnimFrame);
    al::startHitReaction((al::LiveActor*)host, "\220\266\220\254" /* 生成 */);
    field<s32>(host, 0x70)++;
    al::startNerveAction((al::LiveActor*)host, "Disappear");
}

void NoteObj::appearAt(const sead::Vector3f& trans)
{
    if (mIsGot) return;
    al::LiveActor::appear();
    al::setTrans(this, trans);
    al::resetPosition(this);
    al::setVelocityZero(this);
    al::tryStartAction(this, "Wait");
}

const char* NrvNoteObjGenerator::NoteObjGeneratorNrvMove::getName()
{
    return "Move";
}
