#include "Enemy/GhostPlayerRecorder.hpp"
#include "Enemy/GhostPlayerTypes.hpp"
#include "Types.hpp"

void GhostPlayerRecorder::stopGhostPlayer(s32 delay, bool isGoal)
{
    GhostPlayer* ghostPlayer = mGhostPlayer;
    if (!ghostPlayer->mIsStopped || delay < 0) {
        ghostPlayer->mStopTimer = delay;
        ghostPlayer->mIsGoalDeath = isGoal;
    }
}

void GhostPlayerRecorder::restartGhostPlayer(s32 delay)
{
    GhostPlayer* ghostPlayer = mGhostPlayer;
    if (delay >= 0) {
        if (ghostPlayer->mStopTimer >= 0) {
            ghostPlayer->mIsStopped = false;
            ghostPlayer->mStopTimer = -1;
            ghostPlayer->mRestartTimer = -1;
            return;
        }
        if (!ghostPlayer->mIsStopped) return;
    }
    ghostPlayer->mRestartTimer = delay;
}
