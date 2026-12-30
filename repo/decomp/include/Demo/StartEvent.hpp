#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// What is shown before a course starts; its class depends on the name of the object in "StartEventObjInfo".
// 0x60 bytes, as far as is known
class StartEvent : public al::MapObjActor
{
public:
    StartEvent(const sead::SafeString& name); // 00262738
    virtual s32 getWipeOpenStep(); // 00329444 v60
    virtual bool isUseCinemaFrame(); // 00329434 v64
    virtual bool isUpdateDemoOnly(); // 0032943C v68
    virtual bool isDrawDemoOnly(); // 0032942C v6C
    virtual bool isDrawPlayerShadowFirst(); // 0032944C v70

};
