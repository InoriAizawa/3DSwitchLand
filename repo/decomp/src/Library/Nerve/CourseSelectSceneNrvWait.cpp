#include "Library/Nerve/CourseSelectSceneNrvWait.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectScene.hpp"

void CourseSelectSceneNrvWait::execute(al::NerveKeeper* a1)
{
    ((CourseSelectScene*)a1->mHost)->exeWait();
}
