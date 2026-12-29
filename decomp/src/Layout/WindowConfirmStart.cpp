#include "Layout/WindowConfirmStart.hpp"

#include "Item/ItemType.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void rp::startWindowConfirm(al::LayoutActor* window, const char* messageLabel)
{
    sead::FormatFixedSafeString<64> messageBuffer("%s", messageLabel);
    const char* messageText = messageBuffer.cstr();
    sead::FormatFixedSafeString<64> yesBuffer("%s_Yes", messageLabel);
    const char* yesLabel = yesBuffer.cstr();
    sead::FormatFixedSafeString<64> noBuffer("%s_No", messageLabel);
    const char* noLabel = noBuffer.cstr();
    al::MessageHolder* messageHolder = rp::getSystemMessage(messageLabel);
    rp::setPaneStringWithTag(window, "TxtMessage", messageHolder->getText(messageText));
    rp::setPaneSystemMessage(window, "TxtButtonL", messageHolder, noLabel);
    rp::setPaneSystemMessage(window, "TxtButtonR", messageHolder, yesLabel);
    window->appear();
}

const char* rp::getItemAppearSeName(ItemType itemType, s32 kind)
{
    switch (itemType) {
    case cItemType_OneUp: case cItemType_KinokoSuper: case cItemType_KinokoSuperFast: case cItemType_FireFlower: case cItemType_SuperLeaf: case cItemType_BoomerangFlower: case cItemType_SuperStar: case cItemType_PatapataWing: case cItemType_AssistItem:
        return kind == 1 ? "SeSyItemAppear" : "SeSyItemAppearLight";
    case cItemType_Poison: case cItemType_PoisonFast:
        return "SeSyKinokoPoisonAppear";
    case cItemType_Propeller:
        return "SeSyPropellerBlockAppear";
    case cItemType_None: case cItemType_Coin: case cItemType_Coin10: case cItemType_CoinRandom10: case cItemType_CoinInfinity: case cItemType_PopCoin: case cItemType_PopCoin3: case cItemType_PopCoin5: case cItemType_PopCoin5High: case cItemType_PopCoin10: case cItemType_PopCoinRandom5: case cItemType_OneUpFast: case cItemType_FireFlowerForce: case cItemType_SuperLeafForce: case cItemType_SuperLeafNormal: case cItemType_SuperLeafSpecial: case cItemType_BoomerangFlowerForce: default:
        return NULL;
    }
}
