#include "Save/SaveDataAccessSequenceLoad.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvError.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvFormat.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Save/SaveDataReadBroken.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Save/SaveDataAccessSequenceSave.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void SaveDataAccessSequence::exeLoad()
{
    if (al::isFirstStep((al::IUseNerve*)this)) al::requestReadSaveData(data_003E2A94, 0x4800, 0x21);
    if (!al::isSaveDataAccessDone()) return;
    if (rp::isSaveDataAccessSuccess()) {
        nn::applet::enableSleep(true);
        mGameDataHolder->read();
        al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvWait);
        return;
    }
    s32 result = al::getSaveDataLastResult();
    s32 resultModule = (u32)(result & 0x3FC00) >> 0xA;
    if ((resultModule != 0x11 || (result & 0x3FF) < 0x154 || (result & 0x3FF) >= 0x168) && (resultModule != 0x11 || (result & 0x3FF) < 0x64 || (result & 0x3FF) > 0xB3)) {
        if (al::isSaveDataReadBroken()) {
            al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvError);
            return;
        }
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    }
    nn::applet::enableSleep(true);
    al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvWait);
}
