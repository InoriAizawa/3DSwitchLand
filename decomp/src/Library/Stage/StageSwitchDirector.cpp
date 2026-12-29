#include "Library/Stage/StageSwitchAccesser.hpp"

#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/System/StreetPassSystemRead.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::StageSwitchWatcher::update()
{
    s32 isOn = mAccesser->isOnSwitch();
    if (mIsOn != isOn) {
        al::StageSwitchListener* listener = mListener;
        s32 v3 = field<s32>(listener, 0x0);
        ((void (*)(s32))(isOn != 0 ? field<s32>(v3, 0x0) : field<s32>(v3, 0x4)))((s32)listener);
    }
    mIsOn = isOn;
}

bool al::StageSwitchAccesser::isOnSwitch()
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::StageSwitchDirector* stageSwitchDirector = liveActorKit->mStageSwitchDirector;
    s32 switchId = mSwitchId;
    return switchId >= 0 && stageSwitchDirector->mSwitchNum > switchId ? stageSwitchDirector->mSwitches[switchId] : 0;
}

void al::StageSwitchDirector::onSwitch(al::StageSwitchAccesser* accesser)
{
    s32 switchId = accesser->mSwitchId;
    if (switchId >= 0 && mSwitchNum > switchId) mSwitches[switchId] = true;
}

void al::StageSwitchDirector::offSwitch(al::StageSwitchAccesser* accesser)
{
    s32 switchId = accesser->mSwitchId;
    if (switchId >= 0 && mSwitchNum > switchId) mSwitches[switchId] = false;
}

al::StageSwitchDirector::StageSwitchDirector()
{
    mSwitches = NULL;
    mSwitchNum = 0x200;
    mWatcherHolder = NULL;
    void* p = operator new[](0x200);
    mSwitches = (bool*)p;
    s32 switchNum = mSwitchNum;
    if (switchNum > 0) {
        s32 v2 = switchNum & 1;
        s32 v3 = v2;
        if (v3 == 1) field<u8>(p, 0x0) = 0;
        s32 switchNum2 = mSwitchNum;
        s32 v4 = v3 == 1 ? 1 : 0;
        if (switchNum2 > v2) {
            do {
                v2 += 2;
                mSwitches[v4] = false;
                mSwitches[v4 + 1] = false;
                v4 += 2;
            } while (mSwitchNum > v2);
        }
    }
    mWatcherHolder = new al::StageSwitchWatcherHolder(0x100);
    al::registerExecutorUser(this, "\203\130\203\145\201\133\203\127\203\130\203\103\203\142\203\140\203\146\203\102\203\214\203\116\203\136\201\133" /* ステージスイッチディレクター */);
}

void al::StageSwitchDirector::execute()
{
    al::StageSwitchWatcherHolder* watcherHolder = mWatcherHolder;
    for (s32 i = 0; watcherHolder->mWatcherNum > i; i++) {
        watcherHolder->mWatchers[i]->update();
    }
}

al::StageSwitchWatcherHolder::StageSwitchWatcherHolder(s32 maxWatcherNum)
{
    mMaxWatcherNum = maxWatcherNum;
    mWatchers = NULL;
    mWatcherNum = 0;
    mWatchers = (al::StageSwitchWatcher**)operator new[](maxWatcherNum << 2);
}
