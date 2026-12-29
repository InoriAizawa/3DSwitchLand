#include "Layout/PaneMovementSound.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/MatrixMake.hpp"
#include "Library/Memory/CourseSelectResourceHeap.hpp"
#include "Library/Model/JointScaler.hpp"
#include "Library/Nerve/NerveSmoothValue.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescope.hpp"
#include "Types.hpp"

void KinopioPropeller::updateMtx()
{
    sead::Vector3f upDir;
    sead::Vector3f sideDir;
    sead::Vector3f pos;
    sead::Matrix34f rootMtx;
    sead::Vector3f propellerOffset;
    nn::math::MTX34Copy(&rootMtx, al::getJointMtxPtr(mHost, "JointRoot"));
    upDir = *&sead::Vector3f::ey;
    upDir.x = rootMtx.m[0][0];
    upDir.y = rootMtx.m[1][0];
    upDir.z = rootMtx.m[2][0];
    sideDir = *&sead::Vector3f::ez;
    sideDir.x = rootMtx.m[0][1];
    sideDir.y = rootMtx.m[1][1];
    sideDir.z = rootMtx.m[2][1];
    pos = *&sead::Vector3f::zero;
    pos.x = rootMtx.m[0][3];
    pos.y = rootMtx.m[1][3];
    pos.z = rootMtx.m[2][3];
    makeIdentity(&mBlockMtx);
    al::makeMtxUpSidePos(&mBlockMtx, upDir, sideDir, pos);
    ::copyMatrix(&mPropellerMtx, &mBlockMtx);
    if (al::normalizeOrZero(&upDir)) upDir = *&sead::Vector3f::ey;
    propellerOffset.setMul(upDir, 90.0f);
    f32 x24 = mPropellerMtx.m[1][3] + propellerOffset.y;
    f32 x25 = mPropellerMtx.m[2][3] + propellerOffset.z;
    mPropellerMtx.m[0][3] += propellerOffset.x;
    mPropellerMtx.m[1][3] = x24;
    mPropellerMtx.m[2][3] = x25;
}

KinopioPropeller::KinopioPropeller(al::LiveActor* host, const al::ActorInitInfo& info)
{
    sead::Vector3f headScale;
    mBlockModel = NULL;
    mHost = host;
    mPropellerModel = NULL;
    nn::math::MTX34Copy(&mBlockMtx, &sIdentityMatrix34);
    nn::math::MTX34Copy(&mPropellerMtx, &sIdentityMatrix34);
    mIsHideHead = true;
    mBlockModel = al::createPartsModel(mHost, info, "BlockPropeller", "BlockPropeller", "Kinopio", &mBlockMtx);
    al::PartsModel* propellerModel = al::createPartsModel(mHost, info, "BlockPropellerPropeller", "BlockPropellerPropeller", "Kinopio", &mPropellerMtx);
    mPropellerModel = propellerModel;
    al::tryStartAction(propellerModel, "Wait");
    al::JointScaler* jointScaler = al::initJointScaler(mHost, &mIsHideHead, 1);
    headScale.x = 0.0f;
    headScale.y = 0.0f;
    headScale.z = 0.0f;
    jointScaler->addJoint(mHost, "Head", headScale);
}
