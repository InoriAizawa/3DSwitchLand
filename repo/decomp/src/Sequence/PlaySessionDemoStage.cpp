#include "Sequence/PlaySessionDemoStage.hpp"

#include "Save/GameDataFlag.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"

void rp::beginDemoStage(const char* stageName)
{
    PlaySession* playSession = getPlaySession();
    playSession->clear();
    playSession->mDemoStageName = stageName;
    playSession->mCourseIndex = 0;
}
