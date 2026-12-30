#pragma once

#include "Library/Layout/LayoutActor.hpp"

class Guide3DNrvAppear;
class Guide3DNrvEnd;
class Guide3DNrvOff;
class Guide3DNrvOn;
namespace al { class LayoutInitInfo; }

// The hint about the 3D effect: it shows whether 3D is on or off.
// 0x30 bytes
class Guide3D : public al::LayoutActor
{
public:
    Guide3D(const al::LayoutInitInfo& info); // 0031095C
    virtual void appear(); // 0031088C v04
    bool tryEnd(); // 00310918

};

extern Guide3DNrvAppear sGuide3DNrvAppear;
extern Guide3DNrvOn sGuide3DNrvOn;
extern Guide3DNrvOff sGuide3DNrvOff;
extern Guide3DNrvEnd sGuide3DNrvEnd;
