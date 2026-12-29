#include "Enemy/GhostPlayerRecorderInit.hpp"

#include "Enemy/GhostPlayerRecorder.hpp"
#include "Library/Execute/ExecutorFunctorRegister.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003ADE5C;
extern s32 data_003ADE60;

void GhostPlayerRecorder::initSceneObj()
{
    al::FunctorBase functorBase;
    s32 v = data_003ADE5C;
    s32 v2 = data_003ADE60;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5D2C;
    functorBase.mFunctionAdjustment = v2;
    functorBase.mObject = this;
    functorBase.mFunction = v;
    al::registerExecutorFunctor("\203\123\201\133\203\130\203\147\203\166\203\214\203\103\203\204\201\133\213\114\230\136" /* ゴーストプレイヤー記録 */, functorBase);
}

GhostPlayerRecorder::GhostPlayerRecorder()
{
    mFrames = NULL;
    mGhostPlayer = NULL;
    mFrameNum = 0;
    mWriteIndex = 0;
    unk14 = 0;
    mIsStopRecord = 0;
    mIsFirstLap = true;
    mIsLastHidden = true;
}
