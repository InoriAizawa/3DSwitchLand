#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class WindowSaveNrvEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SaveDataAccessSequenceNrvSaveCompleted : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003709CC v00

};

extern WindowSaveNrvEnd sWindowSaveNrvEnd;
