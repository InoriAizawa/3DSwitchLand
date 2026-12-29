#include "Enemy/WalkerStateFind.hpp"

WalkerStateFindParam::WalkerStateFindParam()
    : mFindActionName("Walk")
{
    mFindTime = 0xF;
    mJumpPower = 20.0f;
    mTurnSpeedDegree = 5.0f;
}

WalkerStateFindParam::~WalkerStateFindParam()
{

}
