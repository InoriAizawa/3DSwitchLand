#pragma once

#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Types.hpp"

struct S_003328A4;
struct S_0033290C_4;
struct S_00332950_C;
struct S_00335AAC;
namespace al { class AreaObjGroup; }
namespace al { class ExecuteDirector; }
namespace al { class ExecuteRequestKeeper; }
namespace al { class ExecuteTableHolderDraw; }
namespace al { class ExecuteTableHolderUpdate; }
namespace al { class FunctorBase; }
namespace al { class ISceneObj; }
namespace al { class LayoutActor; }
namespace al { class LayoutSystem; }
namespace al { class LiveActorKit; }
namespace nw { namespace gfx { class RenderContext; } }

// 0x1c bytes, as far as is known
class al::ExecuteDirector
{
public:
    ExecuteDirector(s32 maxActorNum); // 001CCD38
    ~ExecuteDirector(); // 001CCD58
    void registerUser(void* user, const char* listName); // 001CC7B8
    void registerFunctor(const al::FunctorBase& functor, const char* listName); // 001CC958
    void registerFunctorDraw(const al::FunctorBase& functor, const char* listName); // 001CC9CC
    void createExecutorListTable(); // 001CCA14
    void init(); // 001CCA8C
    void registerLayoutActor(al::LayoutActor* actor, const char* updateName, const char* drawName); // 001CC8E4
    void execute(); // 001DD950
    void draw(const char* tableName); // 00332950
    void drawList(const char* tableName, const char* listName); // 003329CC

    s32 mMaxActorNum; // 0
    al::ExecuteTableHolderUpdate* mUpdateTable; // 4
    s32 mDrawTableNum; // 8
    al::ExecuteTableHolderDraw** mDrawTables; // C
    al::ExecuteRequestKeeper* mRequestKeeper; // 10
    nw::gfx::RenderContext* mRenderContext; // 14
    al::LayoutSystem* mLayoutSystem; // 18
};

// 0x4 bytes, as far as is known
struct S_003328A4
{
    const char* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00332950_C
{
    S_00335AAC* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0033290C_4
{
    u8 unk0[0x4];
    al::ExecuteTableHolderUpdate* unk4; // 4
    u8 unk8[0x8];
    s32 unk10; // 10
};

namespace al { bool isExistSceneObj(SceneObjId index); } // 00332838
namespace al { al::ISceneObj* tryGetSceneObj(SceneObjId index); } // 00332864
namespace al { al::AreaObjGroup* getAreaObjGroup(const char* name); } // 00332888
namespace al { void updateKitList(al::LiveActorKit* kit, const char* listName); } // 0033290C
