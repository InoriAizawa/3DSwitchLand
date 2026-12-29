#include "Layout/WindowConfirmSingleStart.hpp"

#include "Layout/CounterCollectCoin.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "System/SafeString.hpp"

void rp::startWindowConfirmSingle(al::LayoutActor* window, const char* messageLabel)
{
    sead::FormatFixedSafeString<64> messageBuffer("%s", messageLabel);
    const char* messageText = messageBuffer.cstr();
    rp::setPaneStringWithTag(window, "TxtMessage", rp::getSystemMessage("WindowConfirmSingleMessage")->getText(messageText));
    rp::setPaneSystemMessage(window, "TxtButton", rp::getSystemMessage("ButtonMessage"), "WindowConfirmSingle_OK");
    window->appear();
}
