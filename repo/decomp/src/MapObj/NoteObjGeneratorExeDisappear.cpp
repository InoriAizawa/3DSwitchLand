#include "MapObj/NoteObjGeneratorExeDisappear.hpp"

#include "Item/LifeTimer.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NoteObjGenerator.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void NoteObjGenerator::exeDisappear()
{
    if (al::isFirstStep(this)) {
        al::hideModel(this);
        for (s32 i = 0; mNoteObjGroup->mActorNum > i; i++) {
            mLifeTimers[i]->start(mLifeTime);
        }
    }
    s32 isBlink = 0;
    s32 noteIndex = isBlink;
    if (mNoteObjGroup->mActorNum > 0) {
        do {
            LifeTimer* lifeTimer = mLifeTimers[noteIndex];
            lifeTimer->update();
            if (!mNoteObjGroup->mActors[noteIndex]->mFlags.mIsDead && mLifeTimers[noteIndex]->isBlinkStep()) isBlink = 1;
            noteIndex++;
        } while (mNoteObjGroup->mActorNum > noteIndex);
        if (isBlink != 0) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyNoteObjBlink");
    }
    if (al::isGreaterEqualStep(this, mLifeTime)) {
        mNoteObjGroup->killAll();
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyNoteObjEnd");
        kill();
    }
}
