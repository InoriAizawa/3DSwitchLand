#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

s32 compareString(const sead::SafeString& string, const sead::SafeString& other); // 0039D06C
s32 findStringIndex(const sead::SafeString& string, const sead::SafeString& token); // 0039D134
