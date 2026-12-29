#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class CommandListCacheBuffer; }
namespace al { class EffectDrawer; }
namespace al { class EffectDrawerParam; }
namespace al { class EffectSystem; }
namespace sead { class Matrix44f; }

// 0x38 bytes
class al::EffectDrawer
{
public:
    EffectDrawer(al::EffectSystem* effectSystem, s32 groupIndex, al::EffectDrawerParam* param); // 001D4A78
    virtual void execute(); // 001D48E0 v00
    virtual void draw() {} // 00330448, v04
    void draw(const sead::Matrix44f& projection, const sead::Matrix34f& view); // 001D4808

    al::EffectSystem* mEffectSystem; // 4
    s32 mGroupIndex; // 8
    al::EffectDrawerParam* mParam; // C
    bool mIsNeedDraw; // 10
    u8 unk11[0x3];
    void* mCommandBuffers[2]; // 14
    s32 mBufferIndex; // 1C
    s32 mBufferSize; // 20
    void* mCommands; // 24
    void* mVertexBuffers[2]; // 28
    u16* mIndexBuffer; // 30
    al::CommandListCacheBuffer* mCacheBuffer; // 34
};
