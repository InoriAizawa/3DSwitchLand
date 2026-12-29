#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class PhotoLayoutNrvAppear;
struct S_00327444;

// 0x4 bytes, as far as is known
struct S_00327444
{
    s32* unk0; // 0
};

namespace rp { u8* getLayoutByml(const sead::SafeString& archiveName, const sead::SafeString& bymlName); } // 0026EC38
s32 func_00327444(S_00327444* a0); // 00327444

extern PhotoLayoutNrvAppear sPhotoLayoutNrvAppear;
