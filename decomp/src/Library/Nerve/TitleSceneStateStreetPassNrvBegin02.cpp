#include "Library/Nerve/TitleSceneStateStreetPassNrvBegin02.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"

void TitleSceneStateStreetPassNrvBegin02::execute(al::NerveKeeper* a1)
{
    ((TitleSceneStateStreetPass*)a1->mHost)->exeBegin();
}
