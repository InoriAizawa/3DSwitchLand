#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "MapObj/SwitchRotateMapParts.hpp"
#include "Types.hpp"

void SwitchRotateMapParts::exeMove()
{
    f32 rotatedDegree;
    if (al::isFirstStep(this)) mRotateSpeed = mRotateDegree / (f32)mRotateStep;
    f32 returnDegree = 0.0f;
    f32 currentDegree = mCurrentDegree;
    f32 rotateSpeed = mRotateSpeed;
    if (!mIsSwitchOn) {
        mCurrentDegree = currentDegree - rotateSpeed;
        if (!(rotateSpeed > returnDegree)) {
            if (currentDegree - rotateSpeed > returnDegree) goto L2D;
        } else if (!(currentDegree - rotateSpeed > returnDegree)) {
            goto L2D;
        }
        returnDegree = currentDegree - rotateSpeed;
    L2D:;
        mCurrentDegree = returnDegree;
        rotatedDegree = mCurrentDegree;
    } else {
        rotatedDegree = currentDegree + rotateSpeed;
        mCurrentDegree = rotatedDegree;
        f32 rotateDegree = mRotateDegree;
        if (!(rotateSpeed > returnDegree)) {
            if (rotatedDegree > rotateDegree) goto L1E;
        } else if (!(rotatedDegree > rotateDegree)) {
            goto L1E;
        }
        rotatedDegree = rotateDegree;
    L1E:;
        mCurrentDegree = rotatedDegree;
    }
    al::setQuatRotatedLocalAxisDegree(this, mInitQuat, mAxis, rotatedDegree);
}
