#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class SaveDataAccessSequenceNrvFormat;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SaveDataAccessSequenceNrvFormat : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003708C8 v00

};

namespace al { bool requestFormatSaveData(s32 maxFileNum, s32 maxDirectoryNum); } // 001D18D4
namespace al { bool isSaveDataAccessDone(); } // 001D1928
