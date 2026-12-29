#include "Item/ItemAppearUtil.hpp"

#include "Demo/DemoSceneObj.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// A small player gets the mushroom instead of the leaf.
void rp::appearItemKinokoSuperOrLeafPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 kinokoSuper;
    if (!rp::isPlayerFigureMini()) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj, 0x51) == 0) {
            kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
            if (kinokoSuper == 0) goto L25;
        } else {
            kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
            if (kinokoSuper == 0) goto L25;
        }
    } else {
        kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
        if (kinokoSuper == 0) goto L25;
    }
    kinokoSuper += 0x60;
L25:;
    vcall<void>(kinokoSuper, 0x8, (s32)&trans, (s32)&quat);
}

void DemoSceneObjHolder::appear()
{
    for (s32 i = 0; mActorNum > i; i++) {
        DemoSceneObj* actors = mActors[i];
        if (actors) actors->setBaseMtx(&mBaseMtx);
    }
}

WindowConfirm* rp::createWindowConfirm(const char* name, const char* messageLabel, const al::LayoutInitInfo& info)
{
    WindowConfirm* window;
    window = new WindowConfirm(name, (al::LayoutInitInfo*)&info);
    sead::FormatFixedSafeString<64> label("%s", messageLabel);
    const char* labelString = label.cstr();
    sead::FormatFixedSafeString<64> yesLabel("%s_Yes", messageLabel);
    const char* yesLabelString = yesLabel.cstr();
    sead::FormatFixedSafeString<64> noLabel("%s_No", messageLabel);
    const char* noLabelString = noLabel.cstr();
    al::MessageHolder* messageHolder = rp::getSystemMessage(messageLabel);
    rp::setPaneStringWithTag((al::LayoutActor*)window, "TxtMessage", messageHolder->getText(labelString));
    rp::setPaneSystemMessage((al::LayoutActor*)window, "TxtButtonL", messageHolder, noLabelString);
    rp::setPaneSystemMessage((al::LayoutActor*)window, "TxtButtonR", messageHolder, yesLabelString);
    return window;
}

bool rp::isSensorPlayerFireBall(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_PlayerFireBall ? 1 : 0;
}
