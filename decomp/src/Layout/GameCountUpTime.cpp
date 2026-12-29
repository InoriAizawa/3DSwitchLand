#include "Layout/GameCountUpTime.hpp"

#include "Layout/CounterWorld.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void GameCountUpTime::setCount(s32 count)
{
    if (count >= 0x64) {
        setTimeText(this, "TxtCountUp", count);
        return;
    }
    setShortTimeText(this, "TxtCountUp", count);
}

void setShortTimeText(al::LayoutActor* actor, const char* paneName, s32 time)
{
    sead::WFormatFixedSafeString<4> wFormatFixedSafeString(L"%c%02d", 0x60, time + (((u32)(s32)(((s64)((u64)(u32)0x10624DD3 * (u32)time)) >> 32) >> 6) * (-0x7D) << 3));
    al::setPaneString(actor, sead::SafeString(paneName), wFormatFixedSafeString.cstr(), 0);
}

f32 GameCountUpTime::getOffsetZ()
{
    return 50.0f;
}
