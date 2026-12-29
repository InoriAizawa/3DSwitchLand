#include "Library/Nn/AppletSleepReply.hpp"

#include "Library/Sead/ListNode.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Types.hpp"

void nn::applet::replySleepQuery(s32 reply)
{
    s32 replyState;
    if (reply == 0) {
        replyState = 3;
    } else {
        if (reply != 1) {
            if (reply == 2) sSleepReplyState = 1;
            return;
        }
        replyState = 2;
    }
    sSleepReplyState = replyState;
    nn::applet::sendSleepQueryReply(reply);
}
