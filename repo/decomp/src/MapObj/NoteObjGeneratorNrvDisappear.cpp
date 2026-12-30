#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObjGenerator.hpp"
#include "MapObj/NoteObjGeneratorNrvDisappearTypes.hpp"

void NrvNoteObjGenerator::NoteObjGeneratorNrvDisappear::execute(al::NerveKeeper* a1)
{
    ((NoteObjGenerator*)a1->mHost)->exeDisappear();
}

const char* NrvNoteObjGenerator::NoteObjGeneratorNrvDisappear::getName()
{
    return "Disappear";
}
