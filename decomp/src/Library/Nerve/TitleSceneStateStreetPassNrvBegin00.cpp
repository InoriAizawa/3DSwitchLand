#include "Library/Nerve/TitleSceneStateStreetPassNrvBegin00.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"

void TitleSceneStateStreetPassNrvBegin00::execute(al::NerveKeeper* a1)
{
    ((TitleSceneStateStreetPass*)a1->mHost)->exeBegin();
}
