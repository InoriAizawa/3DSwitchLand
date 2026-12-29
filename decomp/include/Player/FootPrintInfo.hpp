#pragma once

#include "Types.hpp"

namespace al { class ByamlIter; }

// 0x4 bytes, as far as is known
class FootPrintInfo
{
public:
    const char* getAnimName(s32 index); // 0032BD64
    const char* getAnimType(s32 index); // 0032BDE4
    const char* getMaterialName(s32 index); // 0032BE64
    s32 getNum(); // 0032BEEC
    bool isExist(); // 0032BF3C
    const char* getModelName(s32 index); // 0032BF9C

    al::ByamlIter* mIter; // 0
};
