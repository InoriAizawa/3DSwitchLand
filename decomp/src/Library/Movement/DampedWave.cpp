#include "Library/Movement/DampedWave.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

f32 al::moveTransDampedWave(al::LiveActor* actor, const sead::Vector3f& baseTrans, const sead::Vector3f& dir, f32 rate, f32 waveHeight, f32 startHeight, f32 waveNum)
{
    f32 restRate = 1.0f - rate;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    f32 wave = sinF(rate * 2.0f * 3.1415927f * waveNum) * restRate * waveHeight;
    f32 height = wave + restRate * startHeight;
    al::getTransPtr(actor)->setMulAdd(height, dir, baseTrans);
    return height;
}
