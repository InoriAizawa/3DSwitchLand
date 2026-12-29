#pragma once

#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class ISceneObj; }

// 0x4 bytes
class al::ISceneObj
{
public:
    virtual const char* getSceneObjName() { return NULL; } // never called: not in the game, v00
    virtual void initAfterPlacementSceneObj(const al::ActorInitInfo& info); // 001EBC4C v04
    virtual void initSceneObj(); // 001EBC48 v08

};
