#include "Library/Crt/MathF.hpp"
#include "Raw.hpp"
#include "Types.hpp"

WalkerStateChaseParam::WalkerStateChaseParam(bool isEndless, bool isEndByStatue, const char* chaseActionName, f32 chaseAccel, f32 chaseTimeOutOfSight, f32 chaseTimeMax, f32 turnSpeedDegree, f32 endTime, const char* endActionName)
    : mChaseTimeOutOfSight(toInt(chaseTimeOutOfSight)), mChaseTimeMax(toInt(chaseTimeMax)), mEndTime(toInt(endTime)), mChaseActionName(chaseActionName), mEndActionName(endActionName)
{
    mChaseAccel = chaseAccel;
    mTurnSpeedDegree = turnSpeedDegree;
    mIsEndless = isEndless;
    mIsEndByStatue = isEndByStatue;
}

WalkerStateChaseParam::~WalkerStateChaseParam()
{

}
