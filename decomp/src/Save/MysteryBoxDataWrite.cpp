#include "Save/MysteryBoxDataWrite.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/GxlowDisplayCapture.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "System/ApplicationQuit.hpp"
#include "Types.hpp"

void MysteryBoxData::write(sead::Stream* stream)
{
    stream->writeMemBlock(this, 0x60);
    stream->writeS8(mStageType);
    stream->writeS8(mStarNum);
    stream->writeU8(mIsEmpty);
    stream->writeU64(*(u64*)&mTime);
}

void sead::Stream::writeU64(u64 value)
{
    mFormat->writeU64(mSrc, (u8)mEndian, value);
}

void sead::Stream::writeU8(u8 value)
{
    sead::TextStreamFormat* format = mFormat;
    format->writeU8(mSrc, field<u8>(this, 0xC), value);
}

void rp::showErrorMessage(const char* label)
{
    if (!rp::showErrEula(label)) return;
    nn::applet::disableSleep(true);
    nn::applet::leaveToSystemApplet();
    nn::applet::waitForStarting(NULL, NULL, 0, NULL, NULL, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    al::getApplication()->getRootTask();
    rp::quitThreadsAndCloseApplication();
}

CflResult cfl::getAdditionalInfo(cfl::AdditionalInfo* info, CflDataSource source, void* data, s32 index, bool isCheckFontRegion)
{
    cfl::CharInfo charInfo;
    CflResult v2 = cfl::getCharInfo(&charInfo, source, data, index);
    if (v2 == cCflResult_Success) {
        cfl::replaceRestrictedMii(&charInfo);
        cfl::makeAdditionalInfo(info, &charInfo, isCheckFontRegion);
    }
    return v2;
}
