#include "Library/Layout/LayoutKeeperFindAnim.hpp"

#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Nw/AnimTransform.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

nw::lyt::AnimTransform* al::LayoutKeeper::findAnimTransform(const sead::SafeString& animName)
{
    s32 stringTop2;
    s32 p52;
    s32 v6;
    const char* p = animName.cstr();
    const char* nameBuffer = mNameBuffer;
    const char* p2 = p;
    if (!nameBuffer) nameBuffer = mName;
    sead::FormatFixedSafeString<64> string("%s_%s.bclan", nameBuffer, p2);
    s32 v2 = field<s32>(this, 0x1C);
    s32 v3 = 0;
    if (v2 != 0) {
    L15:;
        for (;;) {
            string.assureTermination();
            const char* p4 = string.cstr();
            const char* p5 = ((sead::SafeString*)(v2 + 16))->cstr();
            if (p4 == p5) break;
            const char* stringTop = string.mStringTop;
            s32 i = 0;
            for (;;) {
                stringTop2 = (s8)stringTop[i];
                if (stringTop2 == 0 && p5[i] == 0) goto L38;
                if (stringTop2 == 0) break;
                p52 = (s8)p5[i];
                if (p52 != 0) {
                    if (stringTop2 < p52) break;
                    if (stringTop2 <= p52) {
                        i++;
                        if (0xFFFF > i) continue;
                        goto L38;
                    }
                }
                v2 = field<s32>(v2, 0x8);
            L44:;
                if (v2 != 0) goto L15;
                goto L3B;
            }
            v2 = field<s32>(v2, 0x4);
            goto L44;
        }
    L38:;
        if (v2 == 0) goto L3E;
        v3 = v2 + 0x18;
    }
L3B:;
    if (v3 != 0) {
        v6 = field<s32>(v3, 0x0);
        return (nw::lyt::AnimTransform*)v6;
    }
L3E:;
    v6 = 0;
    return (nw::lyt::AnimTransform*)v6;
}
