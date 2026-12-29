#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00249498__8;
namespace al { class Effect; }
namespace al { class EffectEmitter; }
namespace al { class EffectInfo; }
namespace al { class EffectKeeper; }
namespace al { class EffectSystem; }
namespace al { class LayoutActor; }
namespace al { class ModelKeeper; }

// 0x4 bytes, as far as is known
struct S_00249498__8
{
    al::Effect* unk0; // 0
};

// 0x68 bytes, as far as is known
class al::Effect
{
public:
    Effect(al::EffectSystem* effectSystem, al::EffectInfo* info, sead::Vector3f* transPtr, sead::Matrix34f* mtx); // 001EA3A4
    bool tryDelete(); // 001E9AD4
    void setMaterialCode(const char* materialCode, bool isInWater); // 001E9B28
    void setClipped(bool isClipped); // 001EA004
    void kill(); // 001EA16C
    bool isExistLoopResource(); // 00336FDC
    void emitEmitter(al::EffectEmitter* emitter, sead::Vector3f* position); // 0023F024
    bool update(); // 001EA218
    void emit(sead::Vector3f* pos); // 001E98D4
    void deleteEmitters(); // 001EA1D4

    const char* mName; // 0
    al::EffectEmitter** mEmitters; // 4
    s32 mEmitterNum; // 8
    al::EffectInfo* mInfo; // C
    sead::Vector3f* mTransPtr; // 10
    sead::Matrix34f* mFollowMtx; // 14
    bool mIsEmitting; // 18
    u8 unk19[0x3];
    sead::FixedSafeString<64> mMaterialName; // 1C
};

// 0x14 bytes, as far as is known
class al::EffectKeeper
{
public:
    EffectKeeper(al::EffectSystem* effectSystem, const char* name, sead::Vector3f* transPtr, sead::Matrix34f* mtx); // 001BFC90
    void connectToModel(al::ModelKeeper* modelKeeper); // 001B93C8
    void endClipped(); // 001BFA9C
    void setInWater(bool isInWater); // 001BFAD8
    void tryDeleteEffect(const char* effectName); // 001BFB28
    void killAll(); // 001BFC08
    void startClipped(); // 0024ADC4
    void update(); // 002553AC
    void connectToPanes(al::LayoutActor* actor); // 001B941C
    void emitEffect(const char* effectName, sead::Vector3f* pos); // 001BF984
    bool tryEmitEffect(const char* effectName, sead::Vector3f* pos); // 001E9994
    al::Effect* findEffect(const char* effectName); // 00249498

    const char* mName; // 0
    s32 mEffectNum; // 4
    al::Effect** mEffects; // 8
    const char* mMaterialCode; // C
    bool mIsNeedUpdate; // 10
    bool mIsInWater; // 11
    u8 unk12[0x2];
};
