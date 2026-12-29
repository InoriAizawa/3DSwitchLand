#include "Layout/FileSelectStarCounter.hpp"

#include "Layout/CounterWorld.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Shows one star character for each star.
// Shows one star character for each star.
void FileSelectFile::setStarNum(s32 starNum)
{
    static const char16 cStar[] = {0x2605, 0};

    mStarNum = starNum;
    sead::WSafeString star(cStar);
    sead::WFixedSafeString<6> text;
    s32 starLength = star.calcLength();
    s32 pos = 0;
    s32 restNum = starNum - 1;
    if (starNum > 0) {
        do {
            pos += text.copyAt(pos, star, starLength);
        } while (restNum-- > 0);
    }
    const char16* message = text.cstr();
    sead::FormatFixedSafeString<128> paneName("TxtStar%d", mFileIndex + 1);
    al::setPaneString(mMenu, sead::SafeString(paneName.mStringTop), message, 0);
}
