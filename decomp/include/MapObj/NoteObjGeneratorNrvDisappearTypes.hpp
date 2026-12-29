#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvNoteObjGenerator { class NoteObjGeneratorNrvDisappear; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvNoteObjGenerator::NoteObjGeneratorNrvDisappear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00170F7C v00
    virtual const char* getName(); // 00364230 v08

};
