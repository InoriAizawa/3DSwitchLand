#include "Library/Layout/PaneMessage.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Collision/CollidedWallUtil.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/CtrDevice.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::setPaneMessageRecursive(nw::lyt::Pane* pane, al::MessageHolder* messageHolder, const char* messageName)
{
    if (pane) {
        nw::ut::internal::RuntimeTypeInfo* parent = pane->getRuntimeTypeInfo();
        while (parent != &sTextBoxTypeInfo) {
            parent = parent->mParent;
            if (!parent) goto L1D;
        }
        if (pane) {
            const char16* text_ = messageHolder->getText(messageName);
            s32 textLength = messageHolder->getTextLength(messageName);
            vcall<void>(pane, 0x7C, (s32)text_, 0, (u16)textLength);
        }
    }
L1D:;
    nw::ut::internal::LinkListNode* next = pane->mChildren.mNode.mNext;
    while (next != &pane->mChildren.mNode) {
        rp::setPaneMessageRecursive((nw::lyt::Pane*)((u8*)next + -0x4), messageHolder, messageName);
        next = next->mNext;
    }
}

bool al::isInPane(nw::lyt::Pane* pane, const sead::Vector2f& position)
{
    sead::Vector3f localPos;
    sead::Vector3f screenPos;
    s32 inverseMtx[14];
    nw::ut::Rect rect;
    nn::math::MTX34Inverse((sead::Matrix34f*)inverseMtx, &pane->mGlobalMtx);
    f32 positionY = position.y;
    screenPos.x = position.x;
    screenPos.y = positionY;
    screenPos.z = 0.0f;
    nn::math::VEC3Transform(&localPos, (sead::Matrix34f*)inverseMtx, &screenPos);
    rect = pane->getPaneRect();
    f32 localX = localPos.x;
    f32 localY = localPos.y;
    field<f32>(inverseMtx, 0x30) = localX;
    field<f32>(inverseMtx, 0x34) = localY;
    if (!(rect.mLeft <= localX) || !(localX <= rect.mRight) || !(rect.mBottom <= localY) || !(localY <= rect.mTop)) return false;
    return true;
}

void al::initLayoutInitInfo(al::LayoutInitInfo* info, al::LiveActorKit* kit)
{
    info->init(kit->mExecuteDirector, kit->mEffectSystem);
}

void al::LayoutInitInfo::init(al::ExecuteDirector* executeDirector, al::EffectSystem* effectSystem)
{
    mExecuteDirector = executeDirector;
    mEffectSystem = effectSystem;
}
