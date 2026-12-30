#include "Library/Nerve/TitleSceneStateStreetPassNrvBegin01.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"

void TitleSceneStateStreetPassNrvBegin01::execute(al::NerveKeeper* a1)
{
    ((TitleSceneStateStreetPass*)a1->mHost)->exeBegin();
}
