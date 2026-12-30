#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ActorLightCtrl; }
namespace al { class ActorMaterialCtrl; }
namespace al { class ExecutorActorModelDrawBase; }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class RenderContext; } }
namespace nw { namespace gfx { class ResGraphicsFile; } }
namespace nw { namespace gfx { class ResModel; } }

// The base of the drawers that draw all actors sharing one model; it should be called al::ExecutorActorModelDrawBase, a name that S_001CA3C8 holds.
// 0x24 bytes, as far as is known
class al::ExecutorActorModelDrawBase
{
public:
    ExecutorActorModelDrawBase(const char* name); // 001CD354
    virtual ~ExecutorActorModelDrawBase() {} // v00
    virtual void addModelNum() {} // pure in the game, v08
    virtual void createDrawers() {} // pure in the game, v0C
    virtual void draw() {} // pure in the game, v10
    virtual void addModel(nw::gfx::Model* model, al::ActorLightCtrl* lightCtrl, al::ActorMaterialCtrl* materialCtrl) {} // pure in the game, v14
    virtual void removeModel(nw::gfx::Model* model) {} // pure in the game, v18
    virtual void updateLight(al::ActorLightCtrl* lightCtrl); // 001CD314 v1C
    void setModelInfo(nw::gfx::Model* model, s32 resModel, s32 resFile, s32 a4, al::ActorLightCtrl* lightCtrl); // 001CD2E8
    void createLightType(s32* defaultLightType); // 001CD318

    const char* mName; // 4
    nw::gfx::Model* mModel; // 8
    nw::gfx::ResModel* mResModel; // C
    nw::gfx::ResGraphicsFile** mResFile; // 10
    nw::gfx::RenderContext* mRenderContext; // 14
    s32 mLightType; // 18
    s32* mLightTypePtr; // 1C
    s32* mListLightTypePtr; // 20
};
