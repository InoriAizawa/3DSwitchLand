#include "Layout/PaneMovementSound.hpp"
#include "Layout/PaneMovementSquash.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void PaneMovementSquash::exeSquash()
{
    sead::Vector2f newPaneScale;
    s32 counterValue;
    f32 prevScaleY = mScaleRate.y;
    f32 minScale = mMinScale;
    f32 newVelocity = (mVelocity + (1.0f - prevScaleY) * mReboundRate) * mFriction;
    mVelocity = newVelocity;
    f32 scaleY = prevScaleY + newVelocity;
    mScaleRate.y = scaleY;
    if (!(scaleY > minScale)) scaleY = minScale;
    f32 maxScale = mMaxScale;
    mScaleRate.y = scaleY;
    bool isSameScaleXY = mIsSameScaleXY;
    if (scaleY > maxScale) scaleY = maxScale;
    mScaleRate.y = scaleY;
    if (isSameScaleXY) {
        mScaleRate.x = scaleY;
    } else {
        mScaleRate.x = 1.0f / scaleY;
    }
    newPaneScale.x = mPaneScale.x * mScaleRate.x;
    newPaneScale.y = mPaneScale.y * scaleY;
    al::setPaneLocalScale(mLayout, mPaneName, newPaneScale);
    f32 newScaleY = mScaleRate.y;
    if ((newScaleY >= 1.0f && prevScaleY < 1.0f) || (newScaleY < 1.0f && prevScaleY >= 1.0f)) {
        al::IUseAudioKeeper* layout = (al::IUseAudioKeeper*)(void*)mLayout;
        PaneMovementSound* soundSquash = mSoundSquash;
        f32 velocity = mVelocity;
        if (layout) layout = (al::IUseAudioKeeper*)((u8*)layout + 0x4);
        if (rp::tryStartPaneMovementSound(layout, soundSquash, velocity) && al::isEqualString(mSoundSquash->mLabel, "SeSyDmWldInt05MotionKuribo")) {
            s32 squashCount = mSquashCount;
            if (squashCount <= 0x4B0) {
                mSquashCount = squashCount + 1;
                if (squashCount + 1 > 2) {
                    if (squashCount + 1 >= 0x19) {
                        if (squashCount + 1 >= 0x7D) {
                            s32 v5 = (s32)(((s64)0x10624DD3 * (squashCount + 1)) >> 32);
                            counterValue = (v5 >> 3) - (v5 >> 0x1F) + 0xA;
                        } else {
                            s32 v7 = (s32)(((s64)0x51EB851F * (squashCount + 1)) >> 32);
                            counterValue = (v7 >> 3) - (v7 >> 0x1F) + 5;
                        }
                    } else {
                        s32 v8 = (s32)(((s64)0x66666667 * (squashCount + 1)) >> 32);
                        counterValue = (v8 >> 1) - (v8 >> 0x1F);
                    }
                    al::IUseAudioKeeper* layout2 = (al::IUseAudioKeeper*)(void*)mLayout;
                    if (layout2) layout2 = (al::IUseAudioKeeper*)((u8*)layout2 + 0x4);
                    al::setSeParam(al::startSeByName(layout2, "SeSyDmWldInt05MotionCounter"), 0xA, (s16)counterValue);
                    if (mSquashCount == 0x3E8) {
                        mSquashCount = 0;
                        al::IUseAudioKeeper* layout3 = (al::IUseAudioKeeper*)(void*)mLayout;
                        if (layout3) layout3 = (al::IUseAudioKeeper*)((u8*)layout3 + 0x4);
                        al::startSeByName(layout3, "SeSyDmWldInt05MotionCmp");
                    }
                    s32 squashCount2 = mSquashCount;
                    s32 v11 = (s32)(((s64)0x51EB851F * squashCount2) >> 32);
                    if (squashCount2 + (((v11 >> 5) - (v11 >> 0x1F)) * (-0x19) << 2) == 0) {
                        al::IUseAudioKeeper* layout4 = (al::IUseAudioKeeper*)(void*)mLayout;
                        if (layout4) layout4 = (al::IUseAudioKeeper*)((u8*)layout4 + 0x4);
                        al::startSeByName(layout4, "SeSyNoteObjComplete");
                    }
                    s32 squashCount3 = mSquashCount;
                    s32 v13 = (s32)(((s64)0x51EB851F * squashCount3) >> 32);
                    if (((v13 >> 3) - (v13 >> 0x1F)) * (-0x19) + squashCount3 == 0) {
                        al::IUseAudioKeeper* layout5 = (al::IUseAudioKeeper*)(void*)mLayout;
                        if (layout5) layout5 = (al::IUseAudioKeeper*)((u8*)layout5 + 0x4);
                        al::startSeByName(layout5, "SeSyDmWldInt05MotionUp");
                    }
                    mSquashCountTimer = 0;
                }
            }
        }
    }
    s32 countTimer = (s8)((u8)mSquashCountTimer + 1);
    mSquashCountTimer = countTimer;
    if (countTimer > 0x1E) {
        mSquashCount = 0;
        mSquashCountTimer = 0;
    }
}
