#include "Library/Nerve/TitleSceneStateStreetPassNrvCreate.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvDisable.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvMessageBoxFull.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvSuccess.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

s32 al::createStreetPassMessageBox()
{
    return alProjectInterface::getSystemKit()->mStreetPassSystem->createMessageBox();
}

void TitleSceneStateStreetPassNrvCreate::execute(al::NerveKeeper* a1)
{
    TitleSceneStateStreetPass* host = (TitleSceneStateStreetPass*)a1->mHost;
    s32 result = al::createStreetPassMessageBox();
    if (result == 0) {
        setExistStreetPassBox(true);
        al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvSuccess);
        return;
    }
    if (result == 2) {
        al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvMessageBoxFull);
        return;
    }
    if (result == 1) return;
    al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvDisable);
}
