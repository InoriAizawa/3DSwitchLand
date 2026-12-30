#include "Player/PlayerPropertyFront.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

void PlayerProperty::setFrontVec(const sead::Vector3f& frontVec)
{
    f32 x = frontVec.x;
    f32 y = frontVec.y;
    mFrontVec.z = frontVec.z;
    mFrontVec.x = x;
    mFrontVec.y = y;
}

void al::makeMtxRotateRadian(sead::Matrix34f* mtx, const sead::Vector3f& rotate)
{
    f32 sinX = sinF(rotate.x);
    f32 sinY = sinF(rotate.y);
    f32 sinZ = sinF(rotate.z);
    f32 cosX = cosF(rotate.x);
    f32 cosY = cosF(rotate.y);
    f32 cosZ = cosF(rotate.z);
    mtx->m[0][0] = cosY * cosZ;
    mtx->m[1][0] = cosY * sinZ;
    mtx->m[2][0] = -sinY;
    mtx->m[0][1] = sinX * sinY * cosZ - cosX * sinZ;
    mtx->m[2][1] = sinX * cosY;
    mtx->m[0][2] = sinX * sinZ + cosX * cosZ * sinY;
    mtx->m[2][2] = cosX * cosY;
    mtx->m[0][3] = 0.0f;
    mtx->m[1][1] = cosX * cosZ + sinX * sinY * sinZ;
    mtx->m[1][2] = sinY * (cosX * sinZ) - sinX * cosZ;
    mtx->m[1][3] = 0.0f;
    mtx->m[2][3] = 0.0f;
}

void al::setSklAnimFrameRate(al::LiveActor* actor, bool isKeepRatio, f32 rate)
{
    al::AnimPlayerSkl* sklAnim = actor->mModelKeeper->mModelCtr->mSklAnim;
    sklAnim->setAnimFrameRate(0, rate);
    if (!isKeepRatio) {
        s32 i = 1;
        if (sklAnim->getAnimObjNum() > 1) {
            do {
                if (actor->mModelKeeper->mModelCtr->mSklAnim->isExistAnimObj(i)) actor->mModelKeeper->mModelCtr->mSklAnim->setAnimFrameRate(i, rate);
                i++;
            } while (sklAnim->getAnimObjNum() > i);
        }
    } else {
        f32 frameRatio = rate / sklAnim->getFrameMax(0);
        s32 j = 1;
        if (sklAnim->getAnimObjNum() > 1) {
            do {
                if (actor->mModelKeeper->mModelCtr->mSklAnim->isExistAnimObj(j)) {
                    f32 frameMax8 = sklAnim->getFrameMax(j);
                    actor->mModelKeeper->mModelCtr->mSklAnim->setAnimFrameRate(j, frameMax8 * frameRatio);
                }
                j++;
            } while (sklAnim->getAnimObjNum() > j);
        }
    }
}

PlayerProperty* PlayerActor::getProperty()
{
    return mParts->mProperty;
}
