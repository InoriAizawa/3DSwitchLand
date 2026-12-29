#pragma once

#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00244E18_;

// 0x8 bytes, as far as is known
struct S_00244E18_
{
    u8 unk0[0x4];
    u8* unk4; // 4
};

namespace al { void splitString(sead::SafeString* head, sead::BufferedSafeString* headBuffer, sead::SafeString* tail, const sead::SafeString& string, s32 splitIndex); } // 00244E18
namespace al { s32 findColonIndex(const sead::SafeString& string); } // 00244FD4
void heapSortPtrArray(sead::PtrArrayImpl* array, void* compare); // 00245170
