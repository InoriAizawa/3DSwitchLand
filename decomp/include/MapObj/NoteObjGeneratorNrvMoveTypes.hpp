#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvNoteObjGenerator { class NoteObjGeneratorNrvMove; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvNoteObjGenerator::NoteObjGeneratorNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00171650 v00
    virtual const char* getName(); // 00364164 v08

};
