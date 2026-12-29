#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineInfo.hpp"
#include "Library/Audio/BgmLineLabel.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void al::BgmLine::prepare(const char* kind)
{
    const char* label;
    mKind = kind;
    s32 i = 0;
    if (mInfo->mLabelNum != 0) {
        while (!al::isEqualString(mInfo->mLabels[i].mKind, kind)) {
            i++;
            if ((u32)mInfo->mLabelNum <= (u32)i) goto L1E;
        }
        label = mInfo->mLabels[i].mLabel;
        goto L1F;
    }
L1E:;
    label = NULL;
L1F:;
    mPlayer->prepare(label);
}

bool al::BgmLine::restart()
{
    const char* isActive = (const char*)mIsActive;
    if (isActive) {
        isActive = mKind;
        if (isActive) {
            mPlayer->stop(0);
            return start(mKind);
        }
    }
    return (s32)isActive;
}
