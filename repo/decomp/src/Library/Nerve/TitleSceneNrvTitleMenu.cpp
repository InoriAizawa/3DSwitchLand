#include "Library/Nerve/TitleSceneNrvTitleMenu.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleScene.hpp"

void TitleSceneNrvTitleMenu::execute(al::NerveKeeper* a1)
{
    ((TitleScene*)a1->mHost)->exeTitleMenu();
}
