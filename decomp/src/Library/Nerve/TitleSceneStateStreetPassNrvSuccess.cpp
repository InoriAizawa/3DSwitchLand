#include "Library/Nerve/TitleSceneStateStreetPassNrvSuccess.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"

void TitleSceneStateStreetPassNrvSuccess::execute(al::NerveKeeper* a1)
{
    ((TitleSceneStateStreetPass*)a1->mHost)->exeSuccess();
}
