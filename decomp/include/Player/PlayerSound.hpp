#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerInput;
class PlayerModelHolder;
namespace al { class Se; }

// 0x14 bytes
class PlayerSound
{
public:
    PlayerSound(); // 001330BC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual al::Se* startSe(const sead::SafeString& name); // 00326C28 v0C
    virtual al::Se* startSystemSe(s32 kind); // 00132C40 v10
    virtual void holdSe(const sead::SafeString& name, s32 frame); // 00326C0C v14
    virtual void stopSe(const sead::SafeString& name, s32 fadeFrame); // 00273AF8 v18
    virtual bool isInWater(); // 001330B4 v1C
    virtual void clearPowerUpInRoom(); // 00132CF4 v20
    virtual void init(PlayerModelHolder* modelHolder, PlayerInput* input); // 00132D00 v24
    virtual void setPowerUpInRoom(bool isPowerUpInRoom); // 00132C38 v28
    bool isPassFrame(s32 frame); // 0026DD98
    void update(); // 00132D0C

    PlayerModelHolder* mModelHolder; // 4
    PlayerInput* mInput; // 8
    f32 mLastMoveFrame; // C
    bool mIsPowerUpInRoom; // 10
    bool mIsInWater; // 11
    bool mIsInWaterBefore; // 12
    u8 unk13[0x1];
};
