#pragma once

#include "Library/Nw/Matrix44f.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00249AF8;
namespace al { class ByamlIter; }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class GraphicsResource; } }
namespace nw { namespace lyt { class ResAnimBlock; } }

// 0x4 bytes, as far as is known
struct S_00249AF8
{
    s32 unk0; // 0
};

// The offsets of the texture names follow it. A content is all animations of one pane or material.
// 0x18 bytes, as far as is known
class nw::lyt::ResAnimBlock
{
public:
    u32 mKind; // 0
    u32 mSize; // 4
    u16 mFrameSize; // 8
    bool mIsLoop; // A
    u8 unkB[0x1];
    u16 mTextureNum; // C
    u16 mContentNum; // E
    s32 mContentOffsetsOffset; // 10
    s32 unk14; // 14
};

// 0x8c bytes, as far as is known
class nw::lyt::DrawInfo
{
public:
    DrawInfo(); // 0024F798
    void setProjectionMtx(const sead::Matrix44f& mtx); // 00249CC8

    s32 unk0; // 0
    sead::Matrix44f mProjectionMtx; // 4
    sead::Matrix34f mViewMtx; // 44
    sead::Vector2f mLocationAdjustScale; // 74
    f32 mGlobalAlpha; // 7C
    nw::lyt::GraphicsResource* mGraphicsResource; // 80
    u8 unk84[0x4];
    u8 mFlags; // 88
    u8 unk89[0x3];
};

namespace al { s32 getInvalidResult(); } // 002499E0
s32 copyString(sead::BufferedSafeString* dst, const sead::SafeString& src, s32 copyLength); // 002499EC
namespace al { bool tryGetArgS32(s32* arg, const al::ByamlIter& iter, const char* key); } // 00249AF8
namespace nn { namespace math { void MTX44Mult(sead::Matrix44f* out, sead::Matrix44f* a, sead::Matrix44f* b); } } // 00249B48
namespace nn { namespace math { void MTX44Copy(sead::Matrix44f* out, sead::Matrix44f* matrix); } } // 00249CA4
