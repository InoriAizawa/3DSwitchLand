#pragma once

#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class EmitterSetBackup; } }
namespace nw { namespace eft { class ResEmitter; } }
namespace nw { namespace eft { class ResEmitterSet; } }
namespace nw { namespace eft { class ResHeader; } }
namespace nw { namespace eft { class Resource; } }
namespace nw { namespace eft { class System; } }

// A loaded effect file: its emitter sets and textures.
// 0xa8 bytes
class nw::eft::Resource
{
public:
    Resource(sead::Heap* heap, nw::eft::ResHeader* header, s32 resourceId, nw::eft::System* system, s32 vramArea); // 002EB798
    virtual ~Resource(); // 002EBA58 v00
    void bindEmitterSet(s32 emitterSetId, nw::eft::EmitterSetBackup* backup, nw::eft::ResEmitter* emitters, s32 emitterNum, const sead::SafeString& name, s32 userData); // 002EB288
    void unbindEmitterSet(nw::eft::EmitterSetBackup* backup, bool isRecreated, bool isKilled); // 002EB680

    nw::eft::System* mSystem; // 4
    s32 mResourceId; // 8
    nw::eft::ResHeader* mHeader; // C
    const char* mNameTable; // 10
    u8* mTextureTable; // 14
    nw::eft::ResEmitterSet* mEmitterSets; // 18
    sead::FixedSafeString<128> mEditorText; // 1C
};
