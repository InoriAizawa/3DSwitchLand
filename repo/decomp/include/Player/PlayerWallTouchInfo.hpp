#pragma once

#include "Math/Vector.hpp"
#include "Player/IPlayerWallTouchInfo.hpp"
#include "Player/PlayerWallTouchInfo_4.hpp"
#include "Types.hpp"

class PlayerProperty;

// Where the player last jumped off a wall and which way the wall faced, until the next landing.
// 0x3c bytes
class PlayerWallTouchInfo : public IPlayerWallTouchInfo, public PlayerWallTouchInfo_4
{
public:
    PlayerWallTouchInfo(); // 0018A838
    virtual bool isTouched(); // 0032C3D8 v04
    virtual sead::Vector3f& getWallNormal(); // 0032C3C8 v0C
    virtual sead::Vector3f& getFirstPosition(); // 0032C3D0 v10
    virtual void reset(); // v18
    void set(PlayerProperty* property, const sead::Vector3f& wallNormal); // 00253A54

    bool mIsTouch; // 8
    bool mIsTouched; // 9
    u8 unkA[0x2];
    sead::Vector3f mPosition; // C
    sead::Vector3f mWallNormal; // 18
    sead::Vector3f mFirstPosition; // 24
    sead::Vector3f mFirstWallNormal; // 30
};
