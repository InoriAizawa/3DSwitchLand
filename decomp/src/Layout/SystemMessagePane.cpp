#include "Layout/SystemMessagePane.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "System/SafeString.hpp"

void rp::setPaneSystemMessageByPaneName(al::LayoutActor* layout, const char* paneName, const char* messageName, const char* labelSuffix)
{
    sead::FormatFixedSafeString<64> label("%s_%s", messageName, labelSuffix);
    const char* labelText = label.cstr();
    al::MessageHolder* messageHolder = rp::getSystemMessage(messageName);
    rp::setPaneMessageRecursive(al::getPane(layout, paneName), messageHolder, labelText);
}
