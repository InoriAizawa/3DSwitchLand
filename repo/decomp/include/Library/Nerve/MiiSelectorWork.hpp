#pragma once

#include "Library/Nerve/FileSelectMenuNrvSelectMiiNewFile.hpp"
#include "Library/Nerve/MiiSelectorConfig.hpp"

// The selector's result and what it is started with, as they lie next to each other on the stack.
// 0x188 bytes, as far as is known
class MiiSelectorWork
{
public:
    MiiSelectorResult mResult; // 0
    MiiSelectorConfig mConfig; // 84
};
