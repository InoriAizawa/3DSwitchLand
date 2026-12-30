#pragma once

#include "Library/Nn/GxLowCommand.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

class DoubleBits;
class FpDigits;
class PrintfState;
struct S_002884E4;
struct S_00288684_0;
struct S_00288D54_0;
struct S_00288D54__;
struct S_002893F8;
struct S_00289444;
struct S_00289464__0;
struct S_00289564;
struct S_00289774;
struct S_002897B4;
struct S_002897DC;
struct S_0028984C;
struct S_0028988C;
namespace nn { namespace gxlow { class Command; } }
namespace nn { namespace gxlow { class CommandQueue; } }
namespace nn { namespace os { class CriticalSection; } }
namespace nn { namespace os { class ScopedLock; } }
namespace sead { class MessageQueue; }

// 0x4 bytes, as far as is known
class nn::os::ScopedLock
{
public:
    ScopedLock(nn::os::CriticalSection* criticalSection); // 0010904C
    ~ScopedLock(); // 001075A0

    nn::os::CriticalSection* mCriticalSection; // 0
};

// 0x20 bytes, as far as is known
struct S_002884E4
{
    u8 unk0[0x20];
};

// 0x24 bytes, as far as is known
struct S_00288D54__
{
    u8 unk0; // 0
    u8 unk1[0x1f];
    s32 unk20; // 20
};

// The two words of a 64-bit floating point number.
// 0x8 bytes, as far as is known
class DoubleBits
{
public:
    u32 mLow; // 0
    u32 mHigh; // 4
};

// What _fp_digits finds out about a number besides its decimal digits.
// 0xc bytes, as far as is known
class FpDigits
{
public:
    s32 mExponent; // 0
    s32 mDigitNum; // 4
    s32 mIsFixed; // 8
};

// 0x4 bytes, as far as is known
struct S_002893F8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00289444
{
    s32 unk0; // 0
};

// The commands for the graphics chip in the memory that is shared with the system.
// 0x4 bytes, as far as is known
class nn::gxlow::CommandQueue
{
public:
    void initialize(s32 address); // 0010A924
    s32 push(nn::gxlow::Command* command); // 00289464

    s32 mAddress; // 0
};

// 0xc bytes, as far as is known
struct S_00289564
{
    u8 unk0[0xc];
};

// 0x4 bytes, as far as is known
struct S_00289774
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002897B4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0028984C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0028988C
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
class sead::MessageQueue
{
public:
    MessageQueue(); // 0028B608
    ~MessageQueue(); // 002DA798
    void allocate(s32 num, sead::Heap* heap); // 0028B5CC
    void free(); // 002DA76C
    bool push(s32 message, s32 blockType); // 0024DD1C
    bool jam(s32 message, s32 blockType); // 002DA744
    s32 pop(s32 blockType); // 002896BC

    s32* mBuffer; // 0
    nn::os::BlockingQueue mMessageQueueInner; // 4
};

// What the C library's printf keeps while it works through a format.
// 0x3c bytes, as far as is known
class PrintfState
{
public:
    void put(s32 letter) { ((void (*)(s32, void*))mPutLetter)(letter, mPutLetterArg); }
    s32 get() { return ((s32 (*)(PrintfState*))mGetLetter)(this); }
    u32 mFlags; // 0
    void* mPutLetter; // 4
    void* mPutLetterArg; // 8
    void* mGetLetter; // C
    void* mFormat; // 10
    s32 mIsWide; // 14
    s32 mWidth; // 18
    s32 mPrecision; // 1C
    s32 mLetterNum; // 20
    char mBuffer[24]; // 24
};

// 0x4 bytes, as far as is known
struct S_00288D54_0
{
    u8 unk0[0x4];
};

// 0x2 bytes, as far as is known
struct S_00289464__0
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0xc bytes, as far as is known
struct S_00288684_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_002897DC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

s32 tolower(s32 c); // 002884E4
s32 _mbrtowc(u16* out, s32 character, MbState* state); // 00288508
s32 __aeabi_idivmod(s32 dividend, s32 divisor); // 00288704
s32 copyStringAt(sead::BufferedSafeString* dst, s32 at, const sead::SafeString& src, s32 copyLength); // 00288930
u8** __rt_ctype_table(); // 00288D3C
FpDigits _fp_digits(char* digits, const DoubleBits* value, s32 wanted, bool isFixed); // 00288D54
s32 _printf_fp_dec_real(PrintfState* state, s32 conversion, va_list args); // 00288FCC
s32 _btod_emul(ExtendedFloat* a, ExtendedFloat* b, s32 roundingMode); // 00289388
s32 _printf_wcs_common(PrintfState* state, const char16* text, s32 length); // 002893B8
s32 _printf_wchar(PrintfState* state, s32 conversion, void* args); // 002893DC
s32 _printf_wstring(PrintfState* state, s32 conversion, void* args); // 002893F8
s32 _printf_cs_common(PrintfState* state, const char* text, s32 length); // 00289404
s32 _printf_char(PrintfState* state, s32 conversion, void* args); // 00289428
s32 _printf_string(PrintfState* state, s32 conversion, void* args); // 00289444
void __aeabi_ldiv0(); // 00289450
void __rt_div0(); // 00289454
namespace nn { namespace fnd { s32 convertDateToDays(s32 year, s32 month, s32 day); } } // 00289564
u32 __aeabi_uidivmod(u32 dividend, u32 divisor); // 0028966C
s32 _printf_hex_common(PrintfState* state, s32 conversion, u32 valueLow, u32 valueHigh); // 002896EC
s32 _printf_int_hex(PrintfState* state, s32 conversion, void* args); // 00289774
s32 _printf_longlong_hex(PrintfState* state, s32 conversion, void* args); // 002897A4
s32 _printf_p(PrintfState* state, s32 conversion, void* args); // 002897B4
s32 _printf_oct_common(PrintfState* state, s32 conversion, u32 valueLow, u32 valueHigh); // 002897DC
s32 _printf_int_oct(PrintfState* state, s32 conversion, void* args); // 0028984C
s32 _printf_longlong_oct(PrintfState* state, s32 conversion, void* args); // 00289874
u64 _ll_udiv10(u32 valueLow, u32 valueHigh); // 0028988C
s32 _printf_int_common(PrintfState* state, s32 count, const char* prefix, s32 prefixLength); // 00289924
s32 _printf_truncate_signed(s32 value, PrintfState* state); // 00289A4C
u32 _printf_truncate_unsigned(u32 value, PrintfState* state); // 00289A70
void _printf_pre_padding(PrintfState* state); // 00289A90
void _printf_post_padding(PrintfState* state); // 00289AE4
