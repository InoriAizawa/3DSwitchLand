#include "Library/Execute/CommandListFindEnd.hpp"

#include "System/Application.hpp"
#include "Types.hpp"

// The address behind the command that writes register 0x238, which ends a command list; NULL if there is none.
u32* al::findCommandListEnd(u32* start, u32* end)
{
    while (start < end) {
        u32 header = start[1];
        s32 isEnd = 0;
        if ((u16)header == 0x238) {
            if (0xF != (s32)(header << 0xC >> 0x1C)) {
                start = (u32*)((u8*)start + (0x1FC & header >> 0x12) + 0x8);
                if (((s32)start & 7) == 0) goto L17;
            } else if ((s32)(header & (s32)0x80000000) == 0) {
                start = (u32*)((u8*)start + (0x1FC & header >> 0x12) + 0x8);
                if (((s32)start & 7) == 0) goto L17;
            } else if (4 == (s32)(header << 5 >> 0x19)) {
                isEnd = 1;
                start = (u32*)((u8*)start + (0x1FC & header >> 0x12) + 0x8);
                if (((s32)start & 7) == 0) goto L17;
            } else {
                start = (u32*)((u8*)start + (0x1FC & header >> 0x12) + 0x8);
                if (((s32)start & 7) == 0) goto L17;
            }
        } else {
            start = (u32*)((u8*)start + (0x1FC & header >> 0x12) + 0x8);
            if (((s32)start & 7) == 0) goto L17;
        }
        start = &start[1];
    L17:;
        if (isEnd != 0) return start;
    }
    start = NULL;
    return start;
}
