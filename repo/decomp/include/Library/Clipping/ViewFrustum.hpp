#pragma once

#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001C0298_28;
struct S_001C0298_34;
struct S_001C0298_3C;
namespace al { class ByamlIter; }
namespace al { class LayoutAnimator; }
namespace al { class LayoutKeeper; }
namespace al { class LayoutPaneGroup; }
namespace al { class LayoutResourceAccessor; }
namespace al { class MessageHolder; }
namespace nw { namespace lyt { class AnimTransform; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Layout; } }
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_001C0298_28
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001C0298_3C
{
    al::LayoutPaneGroup* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001C0298_34
{
    u8 unk0[0x4];
};

// The parts of a layout: the panes, what is loaded for them and their animations.
// 0x40 bytes, as far as is known
class al::LayoutKeeper
{
public:
    LayoutKeeper(const char* archiveName, const al::ByamlIter& initInfo); // 001C08C8
    LayoutKeeper(const char* archiveName, s32 textBufferSize); // 001C0A34
    void initLayout(); // 001C0308
    void initAnimTransforms(); // 001C0414
    void updateAnim(); // 001C0854
    void initTextBoxes(nw::lyt::Pane* pane, al::MessageHolder* message, s32 textBufferSize); // 0024F628
    void initTextBoxes(nw::lyt::Pane* pane, al::MessageHolder* message, const al::ByamlIter& textBufferSizes); // 002D5484
    void calcAnim(); // 0026468C
    al::LayoutPaneGroup* findPaneGroup(const char* groupName); // 0024CC3C
    nw::lyt::AnimTransform* findAnimTransform(const sead::SafeString& animName); // 0033044C
    void clearAnimStarted(); // 001C0298

    const char* mName; // 0
    const char* mNameBuffer; // 4
    nw::lyt::DrawInfo* mDrawInfo; // 8
    nw::lyt::Layout* mLayout; // C
    al::LayoutResourceAccessor* mResourceAccessor; // 10
    al::LayoutAnimator* mMainAnimator; // 14
    al::LayoutAnimator* mCurrentAnimator; // 18
    u8 unk1C[0x18];
    sead::PtrArrayImpl mPaneGroups; // 34
};
