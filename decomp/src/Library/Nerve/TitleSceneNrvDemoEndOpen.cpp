#include "Library/Nerve/TitleSceneNrvDemoEndOpen.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleScene.hpp"

void TitleSceneNrvDemoEndOpen::execute(al::NerveKeeper* a1)
{
    ((TitleScene*)a1->mHost)->exeDemoEnd();
}
