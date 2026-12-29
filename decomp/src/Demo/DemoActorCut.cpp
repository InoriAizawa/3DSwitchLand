#include "Demo/DemoActor.hpp"
#include "Demo/DemoSceneObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void DemoActor::startCut(s32 cut)
{
    const char* actionName = ((DemoSceneObj&)*this).getActionName(cut);
    if (!rp::isDemoActionHideModel(actionName)) {
        if (!rp::isDemoActionShowModel(actionName)) {
            if (actionName) {
                if (mFlags.mIsHideModel) al::showModel(this);
                al::tryStartAction(this, actionName);
            }
        } else if (mFlags.mIsHideModel) {
            al::showModel(this);
        }
    } else if (!mFlags.mIsHideModel) {
        al::hideModel(this);
    }
}

void DemoActor::init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo)
{
    ((DemoSceneObj&)*this).DemoSceneObj::init(info, parentInfo);
    init(info);
}

void DemoActor::end()
{
    makeActorDead();
}

void DemoActor::setBaseMtx(sead::Matrix34f* mtx)
{
    sead::Matrix34f matrix;
    al::multMtx(&matrix, *mtx, DemoSceneObj::mBaseMtx);
    al::updatePoseMtx(this, &matrix);
    makeActorAppeared();
}
