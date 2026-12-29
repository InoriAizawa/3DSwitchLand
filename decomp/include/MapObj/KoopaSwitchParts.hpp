#pragma once

#include "Types.hpp"

class KoopaSwitchNrvPress;
class KoopaSwitchNrvPressHipDrop;
class KoopaSwitchNrvTurn;
class KoopaSwitchNrvWait;
struct S_0012E64C_6C;
struct S_0012E64C_6C_10;

// 0x14 bytes, as far as is known
struct S_0012E64C_6C
{
    u8 unk0[0xc];
    s32 unkC; // C
    S_0012E64C_6C_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0012E64C_6C_10
{
    s32 unk0; // 0
};

extern KoopaSwitchNrvWait sKoopaSwitchNrvWait;
extern KoopaSwitchNrvPress sKoopaSwitchNrvPress;
extern KoopaSwitchNrvPressHipDrop sKoopaSwitchNrvPressHipDrop;
extern KoopaSwitchNrvTurn sKoopaSwitchNrvTurn;
