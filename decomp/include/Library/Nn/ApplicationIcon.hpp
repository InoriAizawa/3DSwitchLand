#pragma once

#include "Types.hpp"

namespace nn { namespace cfg { class ApplicationIcon; } }

// The file "icon" of a program: its titles, settings and pictures.
// 0x36c0 bytes, as far as is known
class nn::cfg::ApplicationIcon
{
public:
    u8 unk0[0x202c];
    u8 mEulaVersionLow; // 202C
    u8 mEulaVersionHigh; // 202D
    u8 unk202E[0x1692];
};
