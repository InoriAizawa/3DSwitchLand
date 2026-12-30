#pragma once

#include "Boss/BunbunStateBattleBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Bunbun;
class BunbunBattleParam;
class BunbunStateBattle;
class BunbunStateBattleNrvDie;
class BunbunStateBattleNrvDiePressDown;
class BunbunStateBattleNrvFireBallDown;
class BunbunStateBattleNrvKouraAttack;
class BunbunStateBattleNrvPressDown;
class BunbunStateBattleNrvRecover;
class BunbunStateBattleNrvRecoverSign;
class BunbunStateBattleNrvSpinAttack;
class BunbunStateBattleNrvTailDown;
class BunbunStateBattleNrvTired;
class BunbunStateBattleNrvWait;
class BunbunStateKouraAttack;
class BunbunStateKouraAttackNrvRecoverShell;
class BunbunStateSpinAttack;
class BunbunStateSpinAttackNrvAttackEnd;
class BunbunStateSpinAttackNrvAttackSign;
struct S_001359CC;
struct S_00135CB8;
struct S_001D375C_8;
struct S_0026CE48_0;
struct S_0032DA18;
struct S_C_003C6C74_14;
struct S_C_003C6C74_20_0;
struct S_C_003C6C74_20_4;
struct S_C_003C6C74_20_8;
struct S_C_003C6C74_20_C;
namespace al { class BgmLine; }
namespace al { class HitSensor; }
namespace al { class IUseAudioKeeper; }
namespace al { class JointLookAtController; }
namespace al { class Se; }

// 0x4 bytes, as far as is known
struct S_C_003C6C74_14
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_001359CC
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x14];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_003C6C74_20_0
{
    s32 unk0; // 0
};

// 0x104 bytes, as far as is known
struct S_00135CB8
{
    u8 unk0; // 0
    u8 unk1[0x7e];
    u8 unk7F; // 7F
    u8 unk80[0x80];
    const char* unk100; // 100
};

// 0x20 bytes, as far as is known
struct S_001D375C_8
{
    u8 unk0[0x1c];
    al::BgmLine* unk1C; // 1C
};

// 0xc bytes, as far as is known
struct S_0026CE48_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_0032DA18
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    f32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_C_003C6C74_20_4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C6C74_20_8
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_C_003C6C74_20_C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// One round of the fight against a Bunbun without fire: it waits, spins, gets tired and recovers, until its life is used up.
// 0x2c bytes
class BunbunStateBattle : public BunbunStateBattleBase
{
public:
    BunbunStateBattle(Bunbun* bunbun, sead::Matrix34f* wallHitMtx1, sead::Matrix34f* wallHitMtx2, const char* roundName); // 00135CB8
    virtual void control(); // 00135C00 v1C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001359CC v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00135570 v24
    virtual bool isDiePressDown(); // 00326D68 v28
    virtual bool isLifeZero(); // 00326D54 v2C
    virtual bool isKouraAttack(); // 00326D74 v30
    void damage(u32 msg); // 0026CE88
    void exeDown(); // 00213950

    s32 mLife; // 10
    s32 mFireBallDamageCount; // 14
    BunbunStateSpinAttack* mStateSpinAttack; // 18
    BunbunStateKouraAttack* mStateKouraAttack; // 1C
    BunbunBattleParam* mParam; // 20
    bool mIsSecondRound; // 24
    u8 unk25[0x3];
    al::JointLookAtController* mJointLookAtController; // 28
};

namespace al { sead::Vector3f* getSceneCameraPos(); } // 0026CCC8
namespace rp { void pauseMiniGameBgm(s32 fadeFrames); } // 0026CCE4
namespace al { al::Se* startSeByNameWithParam(al::IUseAudioKeeper* user, const sead::SafeString& name, s32 paramIndex, s32 value); } // 0026CE48

extern BunbunStateBattleNrvWait sBunbunStateBattleNrvWait;
extern BunbunStateBattleNrvSpinAttack sBunbunStateBattleNrvSpinAttack;
extern BunbunStateBattleNrvTired sBunbunStateBattleNrvTired;
extern BunbunStateBattleNrvRecoverSign sBunbunStateBattleNrvRecoverSign;
extern BunbunStateBattleNrvRecover sBunbunStateBattleNrvRecover;
extern BunbunStateBattleNrvPressDown sBunbunStateBattleNrvPressDown;
extern BunbunStateBattleNrvFireBallDown sBunbunStateBattleNrvFireBallDown;
extern BunbunStateBattleNrvTailDown sBunbunStateBattleNrvTailDown;
extern BunbunStateBattleNrvKouraAttack sBunbunStateBattleNrvKouraAttack;
extern BunbunStateBattleNrvDie sBunbunStateBattleNrvDie;
extern BunbunStateBattleNrvDiePressDown sBunbunStateBattleNrvDiePressDown;
extern BunbunStateSpinAttackNrvAttackSign sBunbunStateSpinAttackNrvAttackSign;
extern BunbunStateSpinAttackNrvAttackEnd sBunbunStateSpinAttackNrvAttackEnd;
extern BunbunStateKouraAttackNrvRecoverShell sBunbunStateKouraAttackNrvRecoverShell;
