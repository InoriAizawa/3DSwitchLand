#include "Demo/DemoBase.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

void DemoBase::init(const al::ActorInitInfo& info)
{

}

void DemoBase::end()
{
    mIsEnd = true;
}

bool DemoBase::update()
{
    s32 isEnd;
    updateNerve();
    if (mIsEnd) {
        isEnd = 1;
    } else {
        control();
        isEnd = 0;
    }
    return isEnd;
}

void DemoBase::control()
{

}

DemoBase::DemoBase(const char* stageName)
{
    mSceneObjHolder = NULL;
    mIsEnd = true;
    mStageName = stageName;
}

void DemoBase::start()
{
    mIsEnd = false;
}

void DemoBase::initSceneObjHolder(const char* stageName, const al::ActorInitInfo& info, s32 playerFigure, al::LiveActor* playerModel, bool isUseModelHolder)
{
    mSceneObjHolder = rp::createDemoSceneObjHolder(stageName, info, playerFigure, playerModel, isUseModelHolder);
}
