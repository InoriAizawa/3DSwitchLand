#include "Library/Nw/SequenceTrackCallback.hpp"

#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceTrack::channelCallback(nw::snd::internal::driver::Channel* channel, s32 status, nw::snd::internal::driver::SequenceTrack* track)
{
    s32 v = 0;
    if (status != v) v = 2;
    if (status == v) channel->clearCallback();
    nw::snd::internal::driver::SequenceSoundPlayer* player = track->mPlayer;
    if (player) player->vf20();
    nw::snd::internal::driver::Channel* channelList = track->mChannelList;
    if (channelList == channel) {
        track->mChannelList = channel->mNext;
    } else {
        for (;;) {
            nw::snd::internal::driver::Channel* next = channelList->mNext;
            if (!next) return;
            if (next == channel) break;
            channelList = next;
        }
        channelList->mNext = channel->mNext;
    }
}
