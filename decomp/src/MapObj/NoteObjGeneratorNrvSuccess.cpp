#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NutLiftNrvMove.hpp"
#include "Library/Nerve/NutLiftNrvSwitchWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObjGeneratorNrvSuccessTypes.hpp"
#include "MapObj/NutLift.hpp"
#include "Raw.hpp"

void NutLift::startMoveBySwitch()
{
    if (!al::isNerve(this, &sNutLiftNrvSwitchWait)) return;
    al::setNerve(this, &sNutLiftNrvMove);
}

const char* NrvNoteObjGenerator::NoteObjGeneratorNrvSuccess::getName()
{
    return "Success";
}

void NrvNoteObjGenerator::NoteObjGeneratorNrvSuccess::execute(al::NerveKeeper* a1)
{
    void* host = a1->mHost;
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0xC)) return;
    vcall<void>(host, 0x14);
}
