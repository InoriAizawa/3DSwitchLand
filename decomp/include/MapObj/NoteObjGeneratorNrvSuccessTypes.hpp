#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvNoteObjGenerator { class NoteObjGeneratorNrvSuccess; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvNoteObjGenerator::NoteObjGeneratorNrvSuccess : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003641FC v00
    virtual const char* getName(); // 003641EC v08

};
