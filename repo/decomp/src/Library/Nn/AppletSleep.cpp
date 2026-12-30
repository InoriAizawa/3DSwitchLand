#include "Library/Nn/AppletSleep.hpp"

#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/NarcArchiveRes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "System/GameSystem.hpp"
#include "System/RootTask.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void nn::applet::disableSleep(bool isReply)
{
    sIsSleepEnabled = false;
    if (!isReply) return;
    sSleepReplyState = 3;
    nn::applet::sendSleepQueryReply(0);
}

bool rp::isHomeOrPowerButtonPressed()
{
    bool isPressed;
    if (!nn::applet::isHomeButtonPressed()) {
        isPressed = nn::applet::isPowerButtonPressed();
        if (!isPressed) return isPressed;
    }
    isPressed = true;
    return isPressed;
}

GameSystem* getGameSystem()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mGameSystem;
}

void* al::Resource::getFile(const sead::SafeString& path)
{
    sead::NarcArchiveRes* archive = mArchive;
    return archive->getFileImpl_(path, NULL);
}
