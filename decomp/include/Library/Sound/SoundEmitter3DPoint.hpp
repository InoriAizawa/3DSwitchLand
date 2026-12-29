#pragma once

#include "Library/Sound/SoundEmitter3D.hpp"
#include "Math/Vector.hpp"

namespace al { class SoundEmitter3DPoint; }
namespace al { class SoundPosition3D; }

// 0x18 bytes
class al::SoundEmitter3DPoint : public al::SoundEmitter3D
{
public:
    SoundEmitter3DPoint(al::SoundPosition3D* position); // 001DA288
    virtual void initShape(); // 001DA284 v20
    virtual void updateShape(); // 001DA274 v24
    virtual sead::Vector3f* calcEmitPosition(const sead::Vector3f& listenerPosition); // 001DA264 v28

};
