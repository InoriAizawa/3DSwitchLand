#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class ResEmitter; } }
namespace nw { namespace eft { class ResEmitterSet; } }
namespace nw { namespace eft { class ResEmitterSetData; } }

// One effect of a file; the second set of values is what the file itself says while the effect editor's data are in use.
// 0x28 bytes, as far as is known
class nw::eft::ResEmitterSet
{
public:
    nw::eft::ResEmitterSetData* mData; // 0
    nw::eft::ResEmitter* mEmitters; // 4
    s32 mEmitterNum; // 8
    s32 mUserData; // C
    nw::eft::ResEmitterSetData* mOriginalData; // 10
    nw::eft::ResEmitter* mOriginalEmitters; // 14
    s32 mOriginalEmitterNum; // 18
    s32 mOriginalUserData; // 1C
    const char* mName; // 20
    u8 unk24[0x4];
};
