#include "Player/PlayerCollisionUtil.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Layout/WindowConfirmSingleParts.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WindowConfirmSingleNrvAppear.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Raw.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003CEAC8[];
extern u8 data_003CEAF8[];
extern u8 data_003CEB0C[];

// The vector's coordinates are keys of the entry itself, not of an entry inside it.
bool al::tryGetByamlV3f(sead::Vector3f* out, const al::ByamlIter& iter)
{
    f32 valueX;
    f32 valueY;
    s32 valueZ[2];
    valueX = 0.0f;
    s32 isFound = 0;
    if (((al::ByamlIter&)iter).tryGetFloatByKey(&valueX, (const char*)data_003A274C)) isFound = 1;
    valueY = 0.0f;
    if (((al::ByamlIter&)iter).tryGetFloatByKey(&valueY, (const char*)data_003A2750)) isFound = 1;
    field<f32>(valueZ, 0x0) = 0.0f;
    bool isFoundZ = ((al::ByamlIter&)iter).tryGetFloatByKey((f32*)valueZ, (const char*)data_003A2754);
    f32 resultX = valueX;
    f32 resultY = valueY;
    f32 resultZ = field<f32>(valueZ, 0x0);
    if (isFoundZ) isFound = 1;
    out->x = resultX;
    out->y = resultY;
    out->z = resultZ;
    return isFound;
}

bool rp::isPlayerVelocityUp(PlayerProperty* property)
{
    return property->mUpVec.x * property->mVelocity.x + property->mUpVec.y * property->mVelocity.y + property->mUpVec.z * property->mVelocity.z > 0.0f ? 1 : 0;
}

bool rp::isPlayerCollidedFloorCode(PlayerCollision* collision, s32 floorCode)
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollisionHitIterator playerCollisionHitIterator;
    playerCollisionHit.mNormal.x = 0.0f;
    playerCollisionHit.mNormal.y = 0.0f;
    playerCollisionHit.mNormal.z = 0.0f;
    playerCollisionHit.mFloorCode = 0;
    playerCollisionHit.mWallCode = 0;
    playerCollisionHit.mSoundCode = 0;
    playerCollisionHit.mCollisionParts = NULL;
    playerCollisionHitIterator.init(collision);
    if (!playerCollisionHitIterator.isEnd()) {
        for (;;) {
            if (playerCollisionHitIterator.isCollided()) {
                playerCollisionHitIterator.get(&playerCollisionHit);
                if (playerCollisionHit.mFloorCode == floorCode) break;
            }
            playerCollisionHitIterator.next();
            if (playerCollisionHitIterator.isEnd()) return false;
        }
        return true;
    }
    return false;
}

WindowConfirmSingle* rp::createWindowConfirmSingle(const char* name, const char* messageLabel, const al::LayoutInitInfo& info)
{
    void* window;
    void* memory = operator new(0x34);
    if (!memory) {
        window = NULL;
    } else {
        new (memory) al::LayoutActor(name);
        window = memory;
        field<s32>(window, 0x8) = (s32)data_003CEB0C;
        field<s32>(window, 0x30) = 0;
        field<s32>(window, 0x0) = (s32)data_003CEAC8;
        field<s32>(window, 0x4) = (s32)data_003CEAF8;
        al::initLayoutActor((al::LayoutActor*)window, info, "WindowConfirmSingle", NULL);
        al::initLayoutAudioKeeper((al::LayoutActor*)window, "WindowConfirm", 4);
        ((al::LayoutActor*)window)->initNerve(&sWindowConfirmSingleNrvAppear, 0);
        al::createPaneGroup((al::LayoutActor*)window, "InOut", 1);
        ButtonGroup* buttonGroup = rp::createButtonGroup((al::LayoutInitInfo*)&info);
        field<s32>(window, 0x30) = (s32)buttonGroup;
        rp::addButton(buttonGroup, (al::LayoutActor*)window, "Button", (const char*)data_003B26FC, 0, "WindowConfirmButton");
    }
    sead::FormatFixedSafeString<64> label("%s", messageLabel);
    const char* labelString = label.cstr();
    rp::setPaneStringWithTag((al::LayoutActor*)window, "TxtMessage", rp::getSystemMessage("WindowConfirmSingleMessage")->getText(labelString));
    rp::setPaneSystemMessage((al::LayoutActor*)window, "TxtButton", rp::getSystemMessage("ButtonMessage"), "WindowConfirmSingle_OK");
    return (WindowConfirmSingle*)window;
}
