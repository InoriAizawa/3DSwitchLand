#include "Library/Sound/SoundLimiterPlayingNum.hpp"

#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

void al::SoundLimiterPlayingNum::doLimit(al::SoundDirector* director)
{
    s32 playingNum = 0;
    sead::ListNode* node = director->mList.mNext;
    sead::ListNode* nextNode = node->mNext;
    s32 prevSeId = cInvalidSoundId;
    while ((s32)node != (s32)director) {
        al::Se* se = (al::Se*)field<s32>(node, 0x8);
        al::SoundProperty* property = se->getProperty();
        if (property && property->mLimitPlayingNum > 0) {
            if (se->getSeId() != prevSeId) {
                prevSeId = se->getSeId();
                playingNum = 0;
            }
            playingNum++;
            if (property->mLimitPlayingNum < playingNum) se->stopByLimit();
        }
        node = nextNode;
        nextNode = nextNode->mNext;
    }
}

al::SoundLimiterPlayingNum::SoundLimiterPlayingNum()
{

}
