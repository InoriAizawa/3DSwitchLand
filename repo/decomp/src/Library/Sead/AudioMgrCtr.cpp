#include "Library/Sead/AudioMgrCtr.hpp"

#include "Library/Sead/AudioTask.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Types.hpp"

extern s32 data_003E2620;

void sead::AudioMgrCtr::calc()
{
    s32 b10[1];
    nw::snd::internal::lockDriverCommand(b10);
    sead::AudioTask::calc();
    nw::snd::internal::unlockDriverCommand(b10);
}

sead::AudioMgrCtr::~AudioMgrCtr()
{
    if (unkC4 != 0) data_003E2620 = 0;
}
