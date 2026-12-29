#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class IThrowObj;
struct S_00125238_0;
struct S_00125238_0_0_0;
struct S_00125238_8;
class ThrowObjQueue;

// The things a boss throws take turns: the one that is thrown goes to the end of the line.
// 0x10 bytes, as far as is known
class ThrowObjQueue
{
public:
    void throwNext(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // 00125238
    void throwNextFromJoint(const sead::Vector3f& velocity); // 001252D8
    void attachNextToJoint(sead::Matrix34f* jointMtx, sead::Vector3f* offset); // 00125378

    S_00125238_0* mObjs; // 0
    s32 mCapacity; // 4
    s32 mFirst; // 8
    s32 mNum; // C
};

// 0x10 bytes, as far as is known
struct S_00125238_0_0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00125238_0
{
    IThrowObj* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00125238_8
{
    u8 unk0[0x4];
};
