#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Sead/GraphicsContext.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ModelRenderer; }
namespace al { class Scene; }
namespace al { class Sequence; }

// Goes from one scene to the next, and answers the HOME menu, the power button and sleep.
// 0x148 bytes, as far as is known
class al::Sequence : public al::NerveExecutor
{
public:
    Sequence(const char* name); // 00318A7C
    ~Sequence(); // 00318C3C
    virtual void init(); // 00318A24 v0C
    virtual void update(); // 00375754 v10
    virtual void unk1(); // 00318A44 v14
    virtual void unk2(); // 00318A60 v18
    virtual void unk3(); // 00318A28 v1C
    virtual bool isDisposable(); // 0037574C v20
    virtual s32 unk4(); // 00375A5C v24
    virtual s32 unk5(); // 00375A44 v28
    virtual bool isEnableApplet(); // 00375A64 v2C
    void updateApplet(); // 0037576C

    sead::FixedSafeString<64> mName; // 8
    al::Scene* mCurrentScene; // 54
    sead::GraphicsContext mGraphicsContext; // 58
    al::ModelRenderer* mModelRenderer; // 144
};
