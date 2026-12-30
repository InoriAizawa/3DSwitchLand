#include "Library/Nn/GyroscopeReaderAxis.hpp"

#include "Library/Nn/GyroscopeReaderDirection.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Turns one axis' measurement into turns per second: the steadier the last ones were, the more it averages them, and the more it takes them for the chip's drift at rest.
void nn::hid::GyroscopeReader::UpdateAxisSpeed(f32* speed, s32* steadyNum, f32* zeroDrift, f32 scale, s32 rawSpeed, s32* history)
{
    s32 sum = rawSpeed;
    history[mHistoryIndex] = sum;
    *steadyNum = 1;
    f32 rawRadius = mZeroDriftRadius / scale;
    s32 radius = rawRadius < 0.0f ? toInt(rawRadius - 0.5f) : toInt(rawRadius + 0.5f);
    s32 latest = sum;
    if (radius == 0) radius = 1;
    s32 lowest = sum - radius;
    s32 highest = sum + radius;
    *speed = (f32)latest;
    s32 historyIndex = mHistoryIndex;
    s32 index = (u8)(historyIndex - 1);
    s32 lastIndex = (u8)(historyIndex - mZeroDriftCount);
    do {
        s32 older = history[index];
        if (older < lowest || older > highest) break;
        sum += older;
        index = (u8)(index - 1);
        (*steadyNum)++;
    } while (index != lastIndex);
    s32 steadyNum2 = *steadyNum;
    f32 steadyRate = (f32)(steadyNum2 - 1) / (f32)(mZeroDriftCount - 1);
    f32 steadyRate4 = steadyRate * steadyRate * (steadyRate * steadyRate);
    f32 speed2 = *speed;
    f32 steadyRate16 = steadyRate4 * steadyRate4 * (steadyRate4 * steadyRate4);
    f32 average = speed2 + ((f32)sum / (f32)steadyNum2 - speed2) * (steadyRate16 * steadyRate16);
    *speed = average;
    if (mIsEnableZeroDrift) {
        f32 zeroDrift2 = *zeroDrift;
        *zeroDrift = zeroDrift2 + (average - zeroDrift2) * (mZeroDriftPower * (steadyRate16 * steadyRate16));
    }
    f32 calibratedSpeed = (*speed - *zeroDrift) * scale;
    *speed = calibratedSpeed;
    if (mIsEnableZeroPlay) {
        f32 zeroPlayRadius = mZeroPlayRadius;
        if (!(calibratedSpeed >= -zeroPlayRadius) || !(calibratedSpeed <= zeroPlayRadius)) {
            mZeroPlayEffect = 0.0f;
            return;
        }
        if (calibratedSpeed < 0.0f) calibratedSpeed = -calibratedSpeed;
        f32 playEffect = 1.0f - calibratedSpeed / zeroPlayRadius;
        f32 zeroPlayEffect = mZeroPlayEffect;
        if (zeroPlayEffect < playEffect) playEffect = zeroPlayEffect;
        mZeroPlayEffect = playEffect;
        *speed = 0.0f;
    }
}
