#pragma once

#include "Types.hpp"

class PlayerAction;
class PlayerActionGraph;
class PlayerActionNode;
struct S_00173F34_0;

// 0x8 bytes, as far as is known
struct S_00173F34_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
class PlayerActionGraph
{
public:
    PlayerActionGraph(); // 00181550
    void move(); // 00181534
    PlayerAction* getCurrentAction(); // 00173F34
    void findNextNode(); // 0018144C
    void init(); // 001814AC
    void moveCollision(); // 00181518
    bool tryChangeNode(); // 00257788
    bool isCurrentActionBind(); // 00173604

    PlayerActionNode* mCurrentNode; // 0
    PlayerActionNode* mNextNode; // 4
    bool mIsNeedSetup; // 8
    u8 unk9[0x3];
};
