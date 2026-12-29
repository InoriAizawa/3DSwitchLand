#include "Library/Collision/SphereMoveHitInfo.hpp"


bool al::isLessMoveRate(const al::SphereMoveHitInfo& a, const al::SphereMoveHitInfo& b)
{
    return a.mMoveRate < b.mMoveRate ? 1 : 0;
}

al::SphereMoveHitInfo::SphereMoveHitInfo()
{

}
