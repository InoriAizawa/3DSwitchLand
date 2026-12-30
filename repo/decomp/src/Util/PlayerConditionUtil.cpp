#include "Util/PlayerConditionUtil.hpp"

#include "Enemy/SamboBody.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Library/Nerve/ButtonGroupNrvPause.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SamboBodyNrvBlowDown.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool SamboBody::isBlowDownOrDead()
{
    bool isDead;
    if (!al::isNerve(this, &sSamboBodyNrvBlowDown)) {
        isDead = mFlags.mIsDead;
        if (!isDead) return isDead;
    }
    isDead = true;
    return isDead;
}

WindowConfirm* rp::startSystemConfirm(const char* label)
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    WindowConfirm* confirmWindow = commonLayoutHolder->mConfirmWindow;
    sead::FormatFixedSafeString<64> messageLabel("%s", label);
    const char* p2 = messageLabel.cstr();
    sead::FormatFixedSafeString<64> yesLabel("%s_Yes", label);
    const char* p4 = yesLabel.cstr();
    sead::FormatFixedSafeString<64> noLabel("%s_No", label);
    const char* p6 = noLabel.cstr();
    al::MessageHolder* messageHolder = rp::getSystemMessage(label);
    rp::setPaneStringWithTag(confirmWindow, "TxtMessage", messageHolder->getText(p2));
    rp::setPaneSystemMessage(confirmWindow, "TxtButtonL", messageHolder, p6);
    rp::setPaneSystemMessage(confirmWindow, "TxtButtonR", messageHolder, p4);
    confirmWindow->appear();
    return confirmWindow;
}

// Damage floors are those with the floor codes DamageFire (2) and Poison (3).
bool rp::isPlayerNotOnDamageFloor(al::LiveActor* actor)
{
    s32 v3;
    al::LiveActor* playerActor = getPlayerActor();
    PlayerCollision* playerCollision = (PlayerCollision*)field<s32>(field<s32>(playerActor, 0x74), 0x14);
    if (!rp::isPlayerCollidedFloorCode(playerCollision, 2) && !rp::isPlayerCollidedFloorCode(playerCollision, 3)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

bool rp::isPlayerSwim(al::LiveActor* actor)
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 v = field<s32>(playerActor, 0x98);
    return vcall<bool>(v, 0x1C);
}

bool rp::isPlayerOnGround(al::LiveActor* actor)
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 v = field<s32>(playerActor, 0x98);
    return vcall<bool>(v, 0x0);
}

void ButtonGroup::pause()
{
    ButtonCursor* cursor = mCursor;
    if (cursor) rp::tryKill(cursor);
    mIsCursorDisabled = true;
    ButtonGroupEntry** p = mEntries.ptrs();
    while (p != &mEntries.ptrs()[mEntries.mPtrNum]) {
        ((*p)->mButton)->invalidateTouch();
        p = &p[1];
    }
    al::setNerve((al::LiveActor*)this, &sButtonGroupNrvPause);
}

void al::setPaneRotate(al::LayoutActor* actor, const sead::SafeString& paneName, const sead::Vector3f& rotate)
{
    nw::lyt::Pane* pane = al::getPane(actor, paneName);
    pane->mRotate = rotate;
    pane->mFlags &= 0xCF;
}
