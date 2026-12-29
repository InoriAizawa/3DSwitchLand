#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0027264C;
struct S_00272854_0;
namespace al { class LiveActor; }
namespace al { class Resource; }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class ResGraphicsFile; } }
namespace nw { namespace gfx { class Skeleton; } }

// 0x30 bytes, as far as is known
struct S_00272854_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x1c bytes, as far as is known
struct S_0027264C
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0xc];
};

namespace al { sead::Matrix34f* getSceneCameraViewMtxPtr(); } // 0027254C
namespace al { nw::gfx::Skeleton* getModelSkeleton(nw::gfx::Model* model); } // 00272568
namespace al { bool isExistModelSkeleton(nw::gfx::Model* model); } // 002725B0
namespace al { const char* getResourceName(al::Resource* resource); } // 00272608
namespace al { const char* getBaseName(const char* path); } // 0027262C
namespace al { bool setupResourceGraphicsFile(al::Resource* resource, const sead::SafeString& fileName, nw::gfx::ResGraphicsFile* shaderFile, bool isFixedModel); } // 0027264C
namespace al { void hideModelIfShow(al::LiveActor* actor); } // 00272854
