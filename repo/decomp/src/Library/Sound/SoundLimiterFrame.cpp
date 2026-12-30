#include "Library/Sound/SoundLimiterFrame.hpp"

#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

void al::SoundLimiterFrame::doLimit(al::SoundDirector* director)
{
    al::SoundProperty* property_ = NULL;
    s32 playingNum = (s32)property_;
    sead::ListNode* node = director->mList.mNext;
    sead::ListNode* nextNode = node->mNext;
    s32 prevSeId = cInvalidSoundId;
    while ((s32)node != (s32)director) {
        al::Se* se = (al::Se*)field<s32>(node, 0x8);
        if (se->getProperty()) {
            if (se->getSeId() != prevSeId) {
                prevSeId = se->getSeId();
                property_ = se->getProperty();
                playingNum = 0;
            }
            if (property_->mLimitFramePlayingNum > 0 && property_->mLimitFrameFrame > 0) {
                if (!se->isStarted()) {
                    playingNum++;
                    if (property_->mLimitFramePlayingNum < playingNum) se->stopByLimit();
                } else if (se->getPlayedFrame() >= 0) {
                    s32 playedFrames = se->getPlayedFrame();
                    if (property_->mLimitFrameFrame - 1 > playedFrames) playingNum++;
                }
            }
        }
        node = nextNode;
        nextNode = nextNode->mNext;
    }
}

al::SoundLimiterFrame::SoundLimiterFrame()
{

}
