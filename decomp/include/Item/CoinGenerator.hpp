#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinGeneratorNrvGenerate;
class CoinGeneratorNrvWait;
namespace al { class ActorInitInfo; }

// 0x64 bytes
class CoinGenerator : public al::MapObjActor
{
public:
    CoinGenerator(const sead::SafeString& name); // 00140AB0
    virtual void init(const al::ActorInitInfo& info); // 001409E4 v04
    virtual void appear(); // 00140A30 v0C

    s32 mCoinNum; // 60
};

extern CoinGeneratorNrvWait sCoinGeneratorNrvWait;
extern CoinGeneratorNrvGenerate sCoinGeneratorNrvGenerate;
