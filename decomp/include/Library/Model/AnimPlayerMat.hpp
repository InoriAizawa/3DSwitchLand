#pragma once

#include "Library/Model/AnimPlayerBase.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_001C34A0_;
namespace al { class AnimPlayerMat; }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace os { class IAllocator; } }

// Really al::AnimPlayerMat, a name that the struct S_001C32D4 holds.
// 0x1c bytes, as far as is known
class al::AnimPlayerMat : public al::AnimPlayerBase
{
public:
    virtual bool updatePlaying(); // 001C3388 v00
    void calcAnim(); // 001C36D4
    void init(S_001C34A0_* resModel, nw::os::IAllocator* allocator); // 001C34A0
    static al::AnimPlayerMat* tryCreate(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator); // 001C3754
    void startAnim(const char* animName, s32 index); // 001C32D4
    const char* getPlayingAnimName(s32 index); // 003307A4
    f32 getAnimFrameMax(const char* animName); // 00262464
    bool isAnimExist(const char* animName); // 0026247C
    f32 getAnimFrame(s32 index); // 00330738
    f32 getAnimFrameRate(s32 index); // 00330788

    nw::gfx::Model* mGfxModel; // C
    sead::PtrArrayImpl mAnims; // 10
};
