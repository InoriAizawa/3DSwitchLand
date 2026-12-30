#pragma once

#include "Library/Sead/ControllerBase.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_002DCCBC;
struct S_002DCE9C;
struct S_C_003DA0B0_118;
namespace sead { class Controller; }
namespace sead { class ControllerWrapper; }

// 0x8 bytes, as far as is known
struct S_002DCE9C
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002DCCBC
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003DA0B0_118
{
    u8 unk0[0x4];
};

// Gives a controller's buttons an order of its own; each of its buttons is one of the controller's.
// 0x16c bytes, as far as is known
class sead::ControllerWrapper : public sead::IDisposer
{
public:
    ControllerWrapper(); // 002DF754
    ~ControllerWrapper(); // 002DF7C4
    SEAD_RTTI_BASE(sead::ControllerWrapper);
    virtual void calc(u32 prevHold, bool prevPointerOn); // 002DF5D4 v0C
    virtual void setIdle_(); // 002DCBF0 v10
    virtual bool isIdle(); // 002DF74C v14
    void registerWith(sead::Controller* controller, bool copiesRepeat); // 002DF544

    sead::ControllerBase mBase; // 10
    sead::Controller* mController; // 140
    bool mIsEnabled; // 144
    u8 unk145[0x3];
    sead::ListNode mListNode; // 148
    u8 mPadBits[28]; // 150
};

s32 atanTable(f32 ratio); // 00222D74

extern sead::Vector2f cInvalidPointer;
extern s32 cInvalidPointerInt[2];
