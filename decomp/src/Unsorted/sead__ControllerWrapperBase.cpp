#include "Unsorted/sead__ControllerWrapperBase.hpp"

#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Controller/PadDataFrame.hpp"
#include "Library/Controller/PadDataPlayer.hpp"
#include "Library/Controller/PadReplayWrapper.hpp"
#include "Library/Controller/PadReplayWrapperTypes.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerWrapper.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void al::PadReplayWrapper::calc(u32 prevHold, bool prevPointerOn)
{
    al::PadDataFrame padDataFrame;
    sead::ControllerWrapper::calc(prevHold, prevPointerOn);
    if (mIsPlaying && mPlayer) {
        padDataFrame.unk0 = 0;
        field<s32>(&padDataFrame, 0x4) = 0;
        copy<2>((u8*)&padDataFrame + 0x8, (void*)&sead::Vector2f::zero);
        al::PadDataPlayer* player = mPlayer;
        player->readNext(&padDataFrame);
        mBase.mPadTrig = padDataFrame.unk0;
        mBase.mPadHold = field<s32>(&padDataFrame, 0x4);
        copy<2>(&mBase.mLeftStick, (u8*)&padDataFrame + 0x8);
        al::PadDataPlayer* player2 = mPlayer;
        if (player2->isEnd()) {
            if (mIsPlaying) {
                al::PadDataPlayer* player3 = mPlayer;
                if (player3) player3->end();
            }
            mIsPlaying = false;
        }
    }
    if (mIsRecording) {
        S_C_003D68F4_178* recorder = mRecorder;
        if (recorder) {
            u32 padHold = mBase.mPadHold;
            padDataFrame.unk0 = mBase.mPadTrig;
            field<s32>(&padDataFrame, 0x4) = padHold;
            copy<2>((u8*)&padDataFrame + 0x8, &mBase.mLeftStick);
            vcall<void>(recorder, 0x0, (s32)&padDataFrame);
        }
    }
}

void al::endPadReplay(s32 port)
{
    al::PadReplayWrapper* padReplayWrapper = al::getPadReplayWrapper(port);
    if (padReplayWrapper->mIsPlaying) {
        al::PadDataPlayer* player = padReplayWrapper->mPlayer;
        if (player) player->end();
    }
    padReplayWrapper->mIsPlaying = false;
}

al::PadReplayWrapper::PadReplayWrapper(sead::Controller* controller)
{
    mPlayer = NULL;
    mIsPlaying = false;
    mRecorder = NULL;
    mIsRecording = false;
    registerWith(controller, true);
}

void sead::ControllerWrapper::registerWith(sead::Controller* controller, bool copiesRepeat)
{
    sead::Controller* controller2 = mController;
    if (controller2) {
        ((sead::ListNode*)((u8*)this + controller2->mWrappersOffset))->erase();
        controller2->mWrappers.mCount--;
        mController = NULL;
    }
    controller->mWrappers.mStartEnd.insertFront((sead::ListNode*)((u8*)this + controller->mWrappersOffset));
    controller->mWrappers.mCount++;
    mController = controller;
    if (!copiesRepeat) return;
    memcpy((void*)mBase.mRepeatDelays, (void*)controller->mBase.mRepeatDelays, 32);
    memcpy((void*)mBase.mRepeatIntervals, (void*)controller->mBase.mRepeatIntervals, 32);
}

al::PadReplayWrapper::~PadReplayWrapper()
{

}
