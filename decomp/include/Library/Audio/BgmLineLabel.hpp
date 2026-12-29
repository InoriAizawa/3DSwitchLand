#pragma once


namespace al { class BgmLineLabel; }

// 0x8 bytes, as far as is known
class al::BgmLineLabel
{
public:
    const char* mKind; // 0
    const char* mLabel; // 4
};
