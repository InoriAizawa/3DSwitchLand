#include "MapObj/PropellerBlockPropeller.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PropellerBlockPropeller::control()
{
    sead::Vector3f vector3;
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Quatf quatf;
    sead::Matrix34f* jointMtx = mJointMtx;
    f32 m = jointMtx->m[1][3];
    f32 m2 = jointMtx->m[2][3];
    vector2.x = jointMtx->m[0][3];
    vector2.y = m;
    vector2.z = m2;
    if (!mIsFollowJointUp) {
        al::updatePoseMtx(this, mJointMtx);
    } else {
        vector.x = 0.0f;
        vector.y = 1.0f;
        vector.z = 0.0f;
        sead::Matrix34f* jointMtx2 = mJointMtx;
        f32 m3 = jointMtx2->m[1][1];
        f32 m4 = jointMtx2->m[2][1];
        vector3.x = jointMtx2->m[0][1];
        vector3.y = m3;
        vector3.z = m4;
        if (!makeVectorRotation(&quatf, &vector, &vector3)) {
            makeIdentity(&matrix);
        } else {
            makeRotation(&matrix, &quatf);
        }
        makeIdentity(&matrix2);
        al::multMtx(&matrix2, matrix, matrix2);
        matrix2.m[0][3] = vector2.x;
        matrix2.m[1][3] = vector2.y;
        matrix2.m[2][3] = vector2.z;
        al::updatePoseMtx(this, &matrix2);
    }
    al::setTrans(this, vector2);
}

PropellerBlockPropeller::PropellerBlockPropeller(al::LiveActor* host, const char* jointName, al::ActorInitInfo* info, const char* name)
    : al::LiveActor(name)
{
    mJointMtx = NULL;
    mIsFollowJointUp = false;
    mHost = host;
    mJointMtx = al::getJointMtxPtr(host, jointName);
    al::initActorWithArchiveName(this, *info, "BlockPropellerPropeller", NULL);
    al::LiveActor::makeActorAppeared();
}
