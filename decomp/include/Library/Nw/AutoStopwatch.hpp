#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/WindowInflation.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0022C858_0_8;
struct S_002B5478__8;
struct S_002B8368;
struct S_002B8368_0;
namespace al { class LayoutAllocator; }
namespace nw { namespace dev { class AutoStopwatch; } }
namespace nw { namespace dev { class Stopwatch; } }
namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class AnimResource; } }
namespace nw { namespace lyt { class FontLink; } }
namespace nw { namespace lyt { class Group; } }
namespace nw { namespace lyt { class GroupContainer; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResAnimBlock; } }
namespace nw { namespace lyt { class ResBlockSet; } }
namespace nw { namespace lyt { class ResGroup; } }
namespace nw { namespace lyt { class ResWindow; } }
namespace nw { namespace lyt { class ResourceAccessor; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { class BinaryBlockHeader; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x4 bytes, as far as is known
class nw::dev::AutoStopwatch
{
public:
    void stop(); // 0022C858

    nw::dev::Stopwatch* mStopwatch; // 0
};

// 0x4 bytes, as far as is known
struct S_0022C858_0_8
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_002B8368_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
class nw::lyt::GroupContainer
{
public:
    nw::lyt::Group* findGroupByName(const char* name); // 002B5598
    void appendGroup(nw::lyt::Group* group); // 002B5588

    nw::ut::internal::LinkListImpl mGroups; // 0
};

// The lists of a layout file that its panes point into.
// 0x10 bytes, as far as is known
class nw::lyt::ResBlockSet
{
public:
    void* mTextureList; // 0
    void* mFontList; // 4
    void* mMaterialList; // 8
    nw::lyt::ResourceAccessor* mResourceAccessor; // C
};

// 0x10 bytes, as far as is known
class nw::lyt::AnimResource
{
public:
    void set(nw::ut::BinaryFileHeader* file); // 002B53D0

    nw::ut::BinaryFileHeader* mFile; // 0
    nw::lyt::ResAnimBlock* mAnimBlock; // 4
    nw::ut::BinaryBlockHeader* mTagBlock; // 8
    nw::ut::BinaryBlockHeader* mShareBlock; // C
};

// 0x14 bytes, as far as is known
struct S_002B5478__8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// Measures how long a function takes. The range of groups is empty in the game, so nothing is measured.
// 0x38 bytes, as far as is known
class nw::dev::Stopwatch
{
public:
    Stopwatch(s32 groupId, const char* name); // 002B9A88

    nw::ut::internal::LinkListNode mLink; // 0
    s32 mCallCount; // 8
    s32 mGroupId; // C
    const char* mName; // 10
    u8 unk14[0x4];
    u32 mTotalTimeLow; // 18
    s32 mTotalTimeHigh; // 1C
    u32 mStartTimeLow; // 20
    s32 mStartTimeHigh; // 24
    u32 mMinTimeLow; // 28
    s32 mMinTimeHigh; // 2C
    u32 mMaxTimeLow; // 30
    s32 mMaxTimeHigh; // 34
};

// 0x4 bytes, as far as is known
struct S_002B8368
{
    S_002B8368_0* unk0; // 0
};

// 0x68 bytes, as far as is known
class nw::lyt::ResWindow
{
public:
    u8 unk0[0x4c];
    nw::lyt::WindowInflation mContentInflation; // 4C
    u8 mFrameNum; // 5C
    u8 unk5D[0x3];
    s32 mContentOffset; // 60
    s32 mFrameTableOffset; // 64
};

// 0x2c bytes, as far as is known
class nw::lyt::Group
{
public:
    Group(nw::lyt::ResGroup* resGroup, nw::lyt::Pane* rootPane); // 002B7460

    u8 unk0[0x4];
    nw::ut::internal::LinkListNode mLink; // 4
    nw::ut::internal::LinkListImpl mPaneLinks; // C
    char mName[17]; // 18
    u8 unk29[0x3];
};

namespace nw { namespace lyt { nw::lyt::FontLink* registerFont(nw::ut::internal::LinkListImpl* list, const char* name, nw::font::ResFont* font, bool isOwned); } } // 002B5478
namespace nw { namespace lyt { nw::font::ResFont* findFont(nw::ut::internal::LinkListImpl* list, const char* name); } } // 002B5520
namespace nw { namespace lyt { void setAllocator(al::LayoutAllocator* allocator); } } // 002B8368
namespace nw { namespace lyt { void* allocFromLayoutAllocator(u32 size, u32 alignment); } } // 002B83BC

extern nw::os::IAllocator* sLytAllocator;
extern al::LayoutAllocator* sLayoutAllocator;
