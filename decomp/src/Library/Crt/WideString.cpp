#include "Library/Crt/WideString.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/PrintfFlag.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/SeadDirectoryEntry.hpp"
#include "Raw.hpp"
#include "Types.hpp"
#include <stdarg.h>

extern s32 sErrno;

s32* getErrnoAddress()
{
    return &sErrno;
}

void _printf_mbs_to_wide(PrintfState* state, const char* text, s32 length)
{
    // The first time only counts how many bytes are needed, and how many characters they are.
    char16 character;
    MbState shift = { 0, 0 };
    s32 size = 0;
    s32 used = 0;
    bool hasPrecision = (state->mFlags & cPrintfFlag_Precision) != 0;
    for (; (!hasPrecision || size < state->mPrecision) && (used < length || text[used] != '\0'); ++used) {
        if (_mbrtowc((u16*)&character, text[used], &shift) == 1) ++size;
    }
    state->mWidth -= size;
    _printf_pre_padding(state);
    shift.mState = shift.mState2 = 0;
    for (s32 i = 0; i < used; ++i) {
        if (_mbrtowc((u16*)&character, text[i], &shift) != 1) continue;
        state->put(character);
        ++state->mLetterNum;
    }
    _printf_post_padding(state);
}

s32 readWideFormatLetter(PrintfState* state)
{
    void* format = state->mFormat;
    state->mFormat = (u8*)format + 0x2;
    return field<u16>(format, 0x0);
}

s32 vwprintfToBuffer(const char16* format, WidePrintBuffer* output, va_list args, void* putLetter)
{
    PrintfState printfState;
    printfState.mPutLetterArg = output;
    printfState.mIsWide = 1;
    printfState.mGetLetter = (void*)&readWideFormatLetter;
    printfState.mFormat = (void*)format;
    printfState.mPutLetter = putLetter;
    return __printf(&printfState, args);
}

void putWideLetter(s32 letter, WidePrintBuffer* buffer)
{
    const char16* position = buffer->mPosition;
    if (position < buffer->mEnd) {
        buffer->mPosition = &position[1];
        *((char16*)position) = letter;
    }
}

const char16* wmemcpy(const char16* dst, const char16* src, s32 num)
{
    memcpy((void*)dst, (void*)src, num << 1);
    return dst;
}

void func_0010CAA4(s32* a0)
{
    *a0 = 0;
}

S_0010CAB0::S_0010CAB0()
{
    unk0 = 0;
    unk4 = 0;
}

void func_0010CAC0(S_0010CAC0* a0)
{
    a0->unk0 = 0;
    a0->unk4 = 0;
}

void func_0010CAD0()
{
    __aeabi_vec_dtor((void*)sPriorityLists, (void*)&destruct<nw::ut::internal::LinkListImpl>, 0xC, 128);
}

void constructDirectoryEntries()
{
    __aeabi_vec_dtor((void*)sDirectoryEntries, (void*)&destruct<sead::DirectoryEntry>, 0x110, 0x200);
}
