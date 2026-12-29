#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvNoteObjGenerator { class NoteObjGeneratorNrvWait; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvNoteObjGenerator::NoteObjGeneratorNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00364184 v00
    virtual const char* getName(); // 00364174 v08

};
