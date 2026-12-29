#include "Library/Layout/PaneTextBuffer.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The text of a text box, or of the one inside the pane.
const char16* al::getPaneStringBuffer(al::LayoutActor* layout, const sead::SafeString& paneName)
{
    s32 stringBuffer;
    nw::lyt::Pane* pane = al::getPane(layout, paneName);
    if ((s32)pane->mChildren.mCount != 0) {
        s32 textBox = (s32)((u8*)pane->mChildren.mNode.mNext + -0x4);
        if (textBox != 0) {
            stringBuffer = field<s32>(textBox, 0xD4);
            return (const char16*)stringBuffer;
        }
    }
    stringBuffer = field<s32>(pane, 0xD4);
    return (const char16*)stringBuffer;
}

void al::startSeByAction(al::IUseAudioKeeper* user, const sead::SafeString& actionName)
{
    if (!user->getAudioKeeper()) return;
    user->getAudioKeeper()->tryStartSeByAction(actionName);
}
