#pragma once

#include "Math/Vector.hpp"
#include "Player/IPlayerCollision.hpp"
#include "Player/IUsePlayerGroundParts.hpp"
#include "Player/PlayerActionConditionWallSlide.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class PlayerArrowChecker;
class PlayerCollisionContact;
class PlayerCollisionHit;
class PlayerCollisionPartsMtxGetter;
class PlayerFrontWallInfo;
class PlayerGroundDepthList;
class PlayerGroundFollower;
class PlayerProperty;
class PlayerSphereChecker;
namespace al { class CollisionParts; }

// Moves the player through the stage as two spheres, with arrows down to the ground, and remembers what was touched.
// 0xb8 bytes
class PlayerCollision : public IPlayerCollision, public IUsePlayerGroundParts, public IUsePlayerFrontWall
{
public:
    PlayerCollision(PlayerCollisionPartsMtxGetter* groundMtxGetter); // 00151B9C
    virtual void clear(); // 002634D4 v00
    virtual void moveNoCollision(); // 00263488 v04
    virtual void moveInAir(); // 00151A2C v08
    virtual void moveInAirNoGround(); // 00150C64 v0C
    virtual void moveOnGround(); // 0014F5A8 v10
    virtual void moveAlongBackWall(); // 00151934 v14
    virtual void push(const sead::Vector3f& pushVec); // 00263064 v18
    virtual void takeOverGroundVelocity(); // 00151484 v1C
    virtual void clearInertia(); // 0015146C v20
    virtual bool isOnGround(); // 00328594 v24
    virtual bool isTouchFrontWall(); // 0032842C v28
    virtual bool isTouchBackWall(); // 00328300 v2C
    virtual bool isTouchCeiling(); // 003282F0 v30
    virtual bool isTouchRightWall(); // 0032843C v34
    virtual bool isTouchLeftWall(); // 00328310 v38
    virtual bool isTouchUpperFrontWall(); // 0032849C v3C
    virtual void getGroundHit(PlayerCollisionHit* hit); // 00217028 v40
    virtual void getFrontWallHit(PlayerCollisionHit* hit); // 0032847C v44
    virtual void getBackWallHit(PlayerCollisionHit* hit); // 0032845C v48
    virtual void getCeilingHit(PlayerCollisionHit* hit); // 0032844C v4C
    virtual void getRightWallHit(PlayerCollisionHit* hit); // 0032848C v50
    virtual void getLeftWallHit(PlayerCollisionHit* hit); // 0032846C v54
    virtual void setSmallBody(); // 0014F59C v58
    virtual void resetSmallBody(); // 00151920 v5C
    virtual void limitVelocity(u32 skipFlags); // 0014F84C v60
    virtual sead::PtrArrayImpl* getGroundParts(); // v64
    virtual sead::PtrArrayImpl* getCeilingParts(); // v68
    virtual sead::PtrArrayImpl* getFrontWallParts(); // v6C
    virtual sead::PtrArrayImpl* getWallParts(); // v70
    virtual bool isExistFrontWall(); // v74
    virtual sead::Vector3f& getFrontWallNormal(); // v78
    virtual s32 vf7C() { return 0; } // never called: not in the game, v7C
    void addSpherePush(sead::Vector3f* pushMin, sead::Vector3f* pushMax, sead::Vector3f* movingPushMin, sead::Vector3f* movingPushMax, s32 index, const sead::Vector3f& sideDir); // 0014FBDC
    bool checkGround(sead::Vector3f* outPush, sead::Vector3f* outMovingPush, const sead::Vector3f& start, f32 snapHeight, f32 unused, const sead::Vector3f& arrow); // 0014FDCC
    void checkLowerSphere(sead::Vector3f* outPush, sead::Vector3f* outMovingPush, const sead::Vector3f& center, const sead::Vector3f& sideDir, bool isCheckGround, bool isInWater); // 00150310
    void checkUpperSphere(sead::Vector3f* outPush, sead::Vector3f* outMovingPush, const sead::Vector3f& center, const sead::Vector3f& sideDir); // 001506E4
    void moveStep(sead::Vector3f* pos, const sead::Vector3f& step, bool isSnapGround, f32 snapHeight, const sead::Vector3f& groundArrow, const sead::Vector3f& sideDir, bool isIgnoreGround, bool isInWater); // 00150DD4
    void checkGroundArrow(const sead::Vector3f& start, const sead::Vector3f& arrow, const sead::Vector3f& basePos, f32 arrowLength, f32 snapHeight, PlayerGroundDepthList* depthList, PlayerGroundDepthList* movingDepthList); // 001511C0
    void recordWallHit(s32 index, const sead::Vector3f& sideDir); // 001514D0
    void addTouchedParts(sead::PtrArrayImpl* array, al::CollisionParts* collisionParts); // 00262FE0
    void addPush(sead::Vector3f* pushMin, sead::Vector3f* pushMax, const sead::Vector3f& pushVec); // 00263074
    void move(const sead::Vector3f& moveVec, bool isIgnoreGround, f32 snapHeight); // 00263108
    void clearPush(); // 002634B0
    void clearContacts(); // 002634D8
    void calcUpperSpherePos(sead::Vector3f* outPos, const sead::Vector3f& pos, bool isSnapGround); // 003281D0
    s32 findNearestArrowHit(const sead::Vector3f& pos); // 003284A4
    bool isWallBelowHit(s32 index); // 00328320

    PlayerProperty* mProperty; // C
    PlayerSphereChecker* mSphereChecker; // 10
    s32 unk14; // 14
    PlayerArrowChecker* mArrowChecker; // 18
    bool mIsSmallBody; // 1C
    u8 unk1D[0x3];
    u32 mSizeChangeTimer; // 20
    PlayerCollisionContact* mGroundContact; // 24
    PlayerCollisionContact* mCeilingContact; // 28
    PlayerCollisionContact* mFrontWallContact; // 2C
    PlayerCollisionContact* mBackWallContact; // 30
    PlayerCollisionContact* mLeftWallContact; // 34
    PlayerCollisionContact* mRightWallContact; // 38
    PlayerGroundFollower* mGroundFollower; // 3C
    sead::Vector3f mPushMin; // 40
    sead::Vector3f mPushMax; // 4C
    sead::Vector3f mInertia; // 58
    sead::Vector3f mGroundVelocity; // 64
    sead::Vector3f mGroundRotateMove; // 70
    sead::Vector3f mGroundRotateAxis; // 7C
    sead::PtrArrayImpl* mGroundParts; // 88
    sead::PtrArrayImpl* mFrontWallParts; // 8C
    sead::PtrArrayImpl* mCeilingParts; // 90
    sead::PtrArrayImpl* mWallParts; // 94
    PlayerFrontWallInfo* mFrontWallInfo; // 98
    bool mIsTouchUpperFrontWall; // 9C
    u8 unk9D[0x3];
    sead::Vector3f mStepPush; // A0
    sead::Vector3f mStepMovingPush; // AC
};
