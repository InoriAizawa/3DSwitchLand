#include "MapObj/NeedleBarCore.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nerve/NeedleBarCoreNrvBreak.hpp"
#include "Library/Nerve/NeedleBarCoreNrvRotate.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NeedleBarParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void NeedleBarCore::endClipped()
{
    al::LiveActor::endClipped();
    if (!al::isNerve(this, &sNeedleBarCoreNrvBreak)) {
        for (s32 i = 0; mNeedleNum * mBarNum > i; i++) {
            NeedleBarParts* parts = mParts[i];
            parts->endClipped();
        }
    }
}

void NeedleBarCore::startClipped()
{
    al::LiveActor::startClipped();
    if (!al::isNerve(this, &sNeedleBarCoreNrvBreak)) {
        for (s32 i = 0; mNeedleNum * mBarNum > i; i++) {
            NeedleBarParts* parts = mParts[i];
            parts->startClipped();
        }
    }
}

void NeedleBarCore::init(const al::ActorInitInfo& info)
{
    sead::Vector3f barDir;
    sead::Vector3f shadowSize;
    sead::Vector3f upDir;
    sead::Vector3f partsTrans;
    sead::Matrix34f partsMtx;
    sead::Matrix34f matrix;
    s32 shadowLength;
    s32 barNum;
    f32 y;
    al::initActor(this, info);
    al::tryGetArg0(&mNeedleNum, info);
    al::tryGetArg1(&mBarNum, info);
    mRotateSpeed = -1.0f;
    al::tryGetArg2(&mRotateSpeed, info);
    shadowLength = -1;
    if (al::tryGetArg3(&shadowLength, info)) {
        sead::Vector3f* vector3f = al::getShadowSize(this, 0);
        f32 x6 = vector3f->x;
        y = vector3f->y;
        shadowSize.z = vector3f->z;
        shadowSize.x = x6;
        shadowSize.y = y;
        shadowSize.y = (f32)shadowLength;
        al::setShadowSize(this, shadowSize, 0);
    }
    mParts = (NeedleBarParts**)operator new[](mNeedleNum * mBarNum << 2);
    s32 i = 0;
    if (mBarNum > 0) {
        do {
            barDir.x = cosF(mRotateDegree * 0.017453292f);
            barDir.y = 0.0f;
            barDir.z = sinF(mRotateDegree * 0.017453292f);
            for (s32 j = 0; mNeedleNum > j; j++) {
                partsTrans.x = barDir.x * (110.0f + (f32)j * 100.0f);
                partsTrans.y = 50.0f;
                partsTrans.z = barDir.z * (110.0f + (f32)j * 100.0f);
                upDir.x = 0.0f;
                upDir.y = 1.0f;
                upDir.z = 0.0f;
                al::makeMtxFrontUpPos(&partsMtx, barDir, upDir, partsTrans);
                s32 needleNum = mNeedleNum;
                s32 partsIndex = i * needleNum + j;
                if (needleNum - 1 != j) {
                    void* p = operator new(0x94);
                    if (!p) {
                        mParts[partsIndex] = (NeedleBarParts*)p;
                    } else {
                        new (p) NeedleBarParts("\203\147\203\121\203\157\201\133\222\206\212\324\225\224" /* トゲバー中間部 */);
                        mParts[partsIndex] = (NeedleBarParts*)p;
                    }
                    mParts[partsIndex]->initParts(info, "NeedleBarMiddle");
                } else {
                    void* p2 = operator new(0x94);
                    if (!p2) {
                        mParts[partsIndex] = (NeedleBarParts*)p2;
                    } else {
                        new (p2) NeedleBarParts("\203\147\203\121\203\157\201\133\220\346\222\133" /* トゲバー先端 */);
                        mParts[partsIndex] = (NeedleBarParts*)p2;
                    }
                    mParts[partsIndex]->initParts(info, "NeedleBarPoint");
                }
                nn::math::MTX34Copy(&matrix, &partsMtx);
                mParts[partsIndex]->setLocalMtx(matrix);
            }
            barNum = mBarNum;
            i++;
            mRotateDegree = (f32)(0x168 / barNum) + mRotateDegree;
        } while (barNum > i);
    }
    al::setClippingInfo(this, NULL, 200.0f + (f32)mNeedleNum * 100.0f);
    rp::initItemPopCoin(this, info, mBarNum);
    al::initNerve(this, &sNeedleBarCoreNrvRotate, 0);
    makeActorAppeared();
}

void NeedleBarCoreNrvRotate::execute(al::NerveKeeper* a1)
{
    sead::Matrix34f rotateMtx;
    sead::Vector3f axis;
    sead::Matrix34f matrix;
    NeedleBarCore* host = (NeedleBarCore*)a1->mHost;
    host->mRotateDegree = al::modf(host->mRotateDegree + host->mRotateSpeed + 360.0f, 360.0f);
    axis.x = 0.0f;
    axis.y = -1.0f;
    axis.z = 0.0f;
    makeQuat((sead::Quatf*)&matrix, &axis, host->mRotateDegree * 0.017453292f);
    makeRotation(&rotateMtx, (sead::Quatf*)&matrix);
    al::multMtx(&rotateMtx, *host->getBaseMtx(), rotateMtx);
    s32 i = 0;
    if (host->mBarNum * host->mNeedleNum > 0) {
        while (!host->mParts[i]->mIsBroken) {
            nn::math::MTX34Copy(&matrix, &rotateMtx);
            host->mParts[i]->updateMtx(matrix);
            i++;
            if (host->mBarNum * host->mNeedleNum <= i) goto L42;
        }
        al::startHitReactionBreak(host);
        al::setNerve(host, &sNeedleBarCoreNrvBreak);
        return;
    }
L42:;
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvNeedleBarRotate", 2);
}

NeedleBarCore::NeedleBarCore(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mBarNum = 1;
    mNeedleNum = 4;
    mParts = NULL;
    mRotateSpeed = -1.0f;
    mRotateDegree = 0.0f;
}

void NeedleBarParts::updateMtx(const sead::Matrix34f& baseMtx)
{
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)&baseMtx);
    al::multMtx(&matrix2, baseMtx, mLocalMtx);
    al::updatePoseMtx(this, &matrix2);
}

void NeedleBarParts::setLocalMtx(const sead::Matrix34f& localMtx)
{
    copyMatrix(&mLocalMtx, (sead::Matrix34f*)&localMtx);
}

void NeedleBarParts::initParts(const al::ActorInitInfo& info, const char* archiveName)
{
    s32 shadowLength;
    sead::Vector3f shadowSize;
    al::initActorWithArchiveName(this, info, archiveName, NULL);
    shadowLength = -1;
    if (al::tryGetArg3(&shadowLength, info)) {
        sead::Vector3f* vector3f = al::getShadowSize(this, 0);
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        shadowSize.z = vector3f->z;
        shadowSize.x = x5;
        shadowSize.y = y;
        shadowSize.y = (f32)shadowLength;
        al::setShadowSize(this, shadowSize, 0);
    }
    al::invalidateClipping(this);
    makeActorAppeared();
}

void NeedleBarCoreNrvBreak::execute(al::NerveKeeper* a1)
{
    sead::Vector3f upDir;
    NeedleBarCore* host = (NeedleBarCore*)a1->mHost;
    if (al::isFirstStep(host)) {
        s32 needleNum = host->mNeedleNum;
        s32 i = 0;
        if (host->mBarNum * needleNum > 0) {
            do {
                if (i % host->mNeedleNum == (s32)((s32)(needleNum + ((u32)needleNum >> 0x1F)) >> 1)) {
                    sead::Vector3f* vector3f = &al::getGravity(host);
                    f32 x9 = -vector3f->y;
                    f32 x10 = -vector3f->x;
                    upDir.z = -vector3f->z;
                    upDir.x = x10;
                    upDir.y = x9;
                    rp::appearPopCoin(host, al::getTrans(host->mParts[i]), upDir, false);
                }
                al::startHitReactionBreak(host->mParts[i]);
                NeedleBarParts* parts = host->mParts[i];
                parts->kill();
                i++;
            } while (host->mBarNum * host->mNeedleNum > i);
        }
    }
}
