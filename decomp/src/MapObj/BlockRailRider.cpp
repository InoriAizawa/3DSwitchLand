#include "MapObj/BlockRailRider.hpp"

#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void BlockRailRider::setRail(BlockRail* rail, f32 coord)
{
    mRail = rail;
    mIsForward = true;
    mCoord = coord;
}

void BlockRailRider::move(sead::Vector3f* pos, sead::Vector3f* dir, f32 speed)
{
    sead::Vector3f overMove;
    sead::Vector3f vector;
    f32 coord;
    f32 newCoord;
    s32 isEndSide;
    BlockRail* endRail;
    f32 moveDistance = speed;
    BlockRail* rail = mRail;
    mIsReachedTerminater = false;
    if (rail) {
        for (;;) {
            coord = mCoord;
            newCoord = mIsForward ? coord + moveDistance : coord - moveDistance;
            mCoord = newCoord;
            if (!(newCoord < 0.0f)) {
                BlockRail* rail2 = mRail;
                f32 length3 = rail2->getLength();
                if (!(length3 <= mCoord)) goto L46;
                BlockRail* rail3 = mRail;
                if (!(moveDistance > 0.0f)) {
                    f32 length9 = rail3->getLength();
                    moveDistance = length9 - mCoord;
                } else {
                    f32 length15 = rail3->getLength();
                    moveDistance = mCoord - length15;
                }
                BlockRail* rail4 = mRail;
                isEndSide = 1;
                endRail = rail4->mEndRail;
                mCoord = rail4->getLength();
            } else {
                isEndSide = 0;
                endRail = mRail->mStartRail;
                mCoord = 0.0f;
                moveDistance = moveDistance > 0.0f ? -newCoord : newCoord;
            }
            if (endRail) {
                bool isTerminater = endRail->isTerminater();
                if (isTerminater) {
                    mIsReachedTerminater = true;
                    goto L46;
                }
                BlockRail* rail5 = mRail;
                if (endRail->mStartRail == rail5) {
                    mRail = endRail;
                    if (isEndSide == 0) mIsForward = !mIsForward ? 1 : 0;
                    mCoord = 0.0f;
                    continue;
                }
                if (endRail->mEndRail != rail5) break;
                mRail = endRail;
                if (isEndSide != 0) mIsForward = !mIsForward ? 1 : 0;
                mCoord = endRail->getLength();
                continue;
            }
            calcPosAndDir(pos, dir);
            vector.setMul(*dir, moveDistance);
            rail = (BlockRail*)pos;
            overMove = vector;
            ((sead::Vector3f*)rail)->setAdd(*pos, overMove);
        L82:;
            mRail = NULL;
            return;
        L46:;
            calcPosAndDir(pos, dir);
            return;
        }
        calcPosAndDir(pos, dir);
        goto L82;
    }
}

void BlockRailRider::reverse()
{
    mIsForward = !mIsForward ? 1 : 0;
}

BlockRailRider::BlockRailRider()
{
    mRail = NULL;
    mCoord = 0.0f;
    mIsForward = true;
    mIsReachedTerminater = false;
}
