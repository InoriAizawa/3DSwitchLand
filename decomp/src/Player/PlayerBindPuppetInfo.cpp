#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerBindPuppetInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerBindPuppetInfo::isBindEndSquat()
{
    return field<s8>(field<s32>(this, 0x4), 0x35);
}

PlayerBindEndParam* PlayerBindPuppetInfo::getBindEndParam()
{
    return (PlayerBindEndParam*)field<s32>(field<s32>(this, 0x4), 0x30);
}

bool PlayerBindPuppetInfo::isBindEndNormal()
{
    return field<s8>(field<s32>(this, 0x4), 0x34);
}

bool PlayerBindPuppetInfo::isTouchDamageFloor()
{
    return field<s8>(field<s32>(this, 0x4), 0x36);
}
