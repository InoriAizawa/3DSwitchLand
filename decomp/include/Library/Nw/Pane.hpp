#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class AnimTransform; } }
namespace nw { namespace lyt { class AnimationLink; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResExtUserDataList; } }
namespace nw { namespace lyt { class ResPane; } }
namespace nw { namespace ut { class Rect; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0xd4 bytes, as far as is known
class nw::lyt::Pane
{
public:
    Pane(nw::lyt::ResPane* resPane); // 0022C8E4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033CC8C v08
    virtual void getVtxColor(nw::lyt::Pane* pane, s32 index) {} // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual void setColorElement(s32 index, u8 value); // 002B6E3C v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual void setVtxColorElement(s32 index, u8 value); // 002B6FC4 v20
    virtual u8 getMaterialNum(); // 0033CBF4 v24
    virtual nw::lyt::Material* getMaterial(s32 index); // 0033CB3C v28
    virtual nw::lyt::Pane* findPaneByName(const char* name, bool isRecursive); // 002B6DAC v2C
    virtual nw::lyt::Material* findMaterialByName(const char* name, bool isRecursive); // 002B6EE8 v30
    virtual void animate(s32 options); // 002B7134 v34
    virtual void animateSelf(s32 options); // 002B688C v38
    virtual void bindAnimation(nw::lyt::AnimTransform* animation, bool isRecursive, bool isDisabled); // 002B6D8C v3C
    virtual void unbindAnimation(nw::lyt::AnimTransform* animation, bool isRecursive); // 002B6E58 v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual void unbindAnimationSelf(nw::lyt::AnimTransform* animation); // 002B99A0 v48
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    virtual void calculateMtx(nw::lyt::DrawInfo* drawInfo); // 002B69A4 v5C
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    virtual s32 vf64() { return 0; } // never called: not in the game, v64
    virtual void drawSelf(nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer); // 0033CCA8 v68
    F2 getVtxPos(); // 00215D98
    void init(); // 002B6FC8
    void removeChild(nw::lyt::Pane* child); // 002B6984
    nw::ut::Rect getPaneRect(); // 0033CB44
    u16 getExtUserDataNum(); // 0033CC7C
    void* getExtUserDataArray(); // 0033CC98
    void addAnimationLink(nw::lyt::AnimationLink* link); // 002B6ED4
    void appendChild(nw::lyt::Pane* child); // 002B6960

    nw::ut::internal::LinkListNode mLink; // 4
    nw::lyt::Pane* mParent; // C
    nw::ut::internal::LinkListImpl mChildren; // 10
    nw::ut::internal::LinkListImpl mAnimations; // 1C
    sead::Vector3f mTranslate; // 28
    sead::Vector3f mRotate; // 34
    sead::Vector2f mScale; // 40
    sead::Vector2f mSize; // 48
    sead::Matrix34f mMtx; // 50
    sead::Matrix34f mGlobalMtx; // 80
    nw::lyt::ResExtUserDataList* mExtUserDataList; // B0
    u8 mAlpha; // B4
    u8 mGlobalAlpha; // B5
    u8 mBasePosition; // B6
    u8 mFlags; // B7
    char mName[17]; // B8
    char mUserData[9]; // C9
    u8 unkD2[0x2];
};
