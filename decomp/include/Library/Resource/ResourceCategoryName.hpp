#pragma once

#include "Library/Sead/TreeMapNodeColor.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MiiIcon;
class MiiIconDrawer;
class MiiTexture;
struct S_001072F0__0;
struct S_0024BBE0__4;
struct S_0024BBE0__4_0;
struct S_0024BE18__4_0;
struct S_0024C12C__0;
namespace al { class ResourceCategory; }
namespace al { class ResourceCategoryBuffer; }
namespace al { class ResourceCategoryIter; }
namespace cfl { class StoreData; }
namespace nw { namespace gfx { class ResGraphicsFile; } }
namespace sead { class StrTreeMap; }
namespace sead { class StrTreeMapNode; }
namespace sead { class StrTreeMapNodeDelegate; }

// 0x4 bytes, as far as is known
struct S_0024BE18__4_0
{
    al::ResourceCategory* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024BBE0__4_0
{
    nw::gfx::ResGraphicsFile* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024BBE0__4
{
    S_0024BBE0__4_0* unk0; // 0
};

// A function of an object to call with each node of a map; like sead::MethodTreeNodeDelegate.
// 0x10 bytes, as far as is known
class sead::StrTreeMapNodeDelegate
{
public:
    s32 unk0; // 0
    void* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};

// 0x18 bytes, as far as is known
struct S_0024C12C__0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
};

// 0x44 bytes, as far as is known
class sead::StrTreeMapNode
{
public:
    S_001072F0__0* unk0; // 0
    sead::StrTreeMapNode* mLeft; // 4
    sead::StrTreeMapNode* mRight; // 8
    TreeMapNodeColor mColor; // C
    u8 unkD[0x3];
    sead::SafeString mKey; // 10
    void* mValue; // 18
    sead::StrTreeMap* mMap; // 1C
    char mKeyBuffer[36]; // 20
};

// 0x8 bytes, as far as is known
class al::ResourceCategoryIter
{
public:
    s32 mIndex; // 0
    al::ResourceCategoryBuffer* mBuffer; // 4
};

// 0x10 bytes, as far as is known
class al::ResourceCategoryBuffer
{
public:
    al::ResourceCategory** mBuffer; // 0
    s32 mCapacity; // 4
    s32 mHead; // 8
    s32 mSize; // C
};

// Draws Miis into textures, with a depth buffer that all of them share.
// 0x8 bytes, as far as is known
class MiiIconDrawer
{
public:
    MiiIconDrawer(); // 001CABC0
    void allocDepthBuffer(s32 width, s32 height); // 00262690
    void drawDefault(s32 index, MiiTexture* texture); // 001CAB88
    void drawStoreData(cfl::StoreData* mii, MiiTexture* texture, s32 expression); // 0027BA6C
    u32 draw(MiiIcon* icon, MiiTexture* texture); // 0024C12C

    void* mDepthBuffer; // 0
    s32 mPixelNum; // 4
};

namespace sead { void forEachStrTreeMapNode(sead::StrTreeMapNode* node, const sead::StrTreeMapNodeDelegate& delegate); } // 0024BBE0
namespace sead { void forEachStrTreeMapNodeToRemove(sead::StrTreeMapNode* node, const sead::StrTreeMapNodeDelegate& delegate); } // 0024BE18
void glBindRenderbuffer(s32 target, s32 renderBuffer); // 0024BE94
void glBindFramebuffer(s32 target, s32 frameBuffer); // 0024BFDC
