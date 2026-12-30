#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

class GeneratorBox;
namespace al { class ActorInitInfo; }

// 0x68 bytes
class GeneratorBoxChild : public al::MapObjActor
{
public:
    GeneratorBoxChild(const sead::SafeString& name); // 0017E428
    virtual void appear(); // 0017E3F4 v0C
    void startBound(); // 0017E2D0
    void initChild(const al::ActorInitInfo& info, const char* archiveName); // 0017E300
    void startDisappear(); // 0017E35C
    bool tryStartTimeUp(); // 0017E38C

    GeneratorBox* mParent; // 60
    GeneratorBoxChild* mNextChild; // 64
};
