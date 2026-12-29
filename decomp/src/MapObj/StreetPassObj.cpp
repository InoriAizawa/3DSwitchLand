#include "MapObj/StreetPassObj.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/KuriboParts.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/KuriboTailSearch.hpp"
#include "Enemy/KuriboTower.hpp"
#include "Enemy/KuriboTowerChild.hpp"
#include "Enemy/KuriboTowerStack.hpp"
#include "Enemy/TentenGenerator.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/CoinCollect.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/IUseCoinObserver.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/CoinPopUpGatheringObserver.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/StreetPassObjFunctor.hpp"
#include "MapObj/StreetPassObjInfo.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/MysteryBoxReceived.hpp"
#include "Save/PlaySessionBonus.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern s32 data_003BF430;
extern s32 data_003BF434;
extern u8 data_003BF438[];

void rp::appearCoinCollectBound(al::LiveActor* actor, const sead::Vector3f& trans)
{
    (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCoinCollect(actor))->appearBound(trans);
}

void StreetPassObj::init(const al::ActorInitInfo& info)
{
    s32 be0[45];
    StreetPassObjPattern* free;
    StreetPassObjInfo* free2;
    s32 size9;
    s32 size11;
    s32 objIndex;
    StreetPassObjPatternList* patterns2;
    s32 patternIndex;
    s32 ptrNum3;
    StreetPassObjPattern* streetPassObjPattern3;
    const char* enemyName;
    StreetPassObjPattern* streetPassObjPattern4;
    s32 reward;
    s32 childNum;
    s32 tentenNum2;
    al::LiveActor* liveActor2;
    al::LiveActor* liveActor3;
    s32 v83;
    al::initActorWithArchiveName(this, info, "StreetPassObj", NULL);
    void* targetArray = operator new(0xC);
    if (targetArray) {
        field<s32>(targetArray, 0x0) = 0;
        field<s32>(targetArray, 0x4) = 0;
        field<s32>(targetArray, 0x8) = 0;
    }
    mTargets = (sead::PtrArrayImpl*)targetArray;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)targetArray, 0xA, NULL, 4);
    MysteryBoxData* mysteryBoxData = rp::getMysteryBoxData();
    mPatternIndex = mysteryBoxData->mStageType;
    new ((void*)((s32)be0 + 0x50)) al::ByamlIter(al::findOrCreateResource("ObjectData/StreetPassObj")->getByml("ObjectList"));
    new ((void*)((s32)be0 + 0x70)) al::ActorFactory();
    void* patternTable = operator new(0x14);
    if (patternTable) {
        field<s32>(patternTable, 0x0) = 0;
        field<s32>(patternTable, 0x4) = 0;
        field<s32>(patternTable, 0x8) = 0;
        field<s32>(patternTable, 0xC) = 0;
        field<s32>(patternTable, 0x10) = 0;
    }
    mPatterns = (StreetPassObjPatternList*)patternTable;
    s32 patternNum = ((al::ByamlIter*)((s32)be0 + 0x50))->getSize();
    if (patternNum > 0) {
        void* p6 = allocFromHeap(patternNum * 0x18, NULL, 4);
        if (p6) {
            field<s32>(patternTable, 0xC) = (s32)p6;
            if (patternNum - 1 > 0) {
                s32 v10 = 0;
                s32 v11 = patternNum - 1;
                do {
                    v11--;
                    field<s32>(p6, v10 * 4) = (s32)((u8*)p6 + v10 * 4 + 0x14);
                    v10 += 5;
                } while (v11 != 0);
            }
            field<s32>(p6, patternNum * 20 - 0x14) = 0;
            field<s32>(patternTable, 0x10) = (s32)p6;
            ((sead::PtrArrayImpl*)patternTable)->setBuffer(patternNum, (u8*)p6 + patternNum * 20);
        }
    }
    s32 i = 0;
    s32 size3 = ((al::ByamlIter*)((s32)be0 + 0x50))->getSize();
    if (size3 > 0) {
        do {
            new ((void*)((s32)be0 + 0x38)) al::ByamlIter();
            ((al::ByamlIter*)((s32)be0 + 0x50))->tryGetIterByIndex((al::ByamlIter*)((s32)be0 + 0x38), i);
            StreetPassObjPatternList* patterns = mPatterns;
            if (patterns->mPtrNum >= patterns->mPtrNumMax) {
                free = NULL;
            } else {
                free = patterns->mFree;
                if (free) {
                    patterns->mFree = (StreetPassObjPattern*)free->mPtrNum;
                    free->mPtrNum = 0;
                    free->mPtrNumMax = 0;
                    free->mPtrs = NULL;
                    free->mFree = NULL;
                    free->mWork = NULL;
                }
                s32 ptrNum = patterns->mPtrNum;
                if (ptrNum < patterns->mPtrNumMax) {
                    patterns->mPtrs[ptrNum] = free;
                    patterns->mPtrNum++;
                }
            }
            s32 objNum = ((al::ByamlIter*)((s32)be0 + 0x38))->getSize();
            if (objNum > 0) {
                StreetPassObjPattern* streetPassObjPattern = free;
                void* p7 = allocFromHeap(objNum * 0xC, NULL, 4);
                if (p7) {
                    streetPassObjPattern->mFree = (StreetPassObjInfo*)p7;
                    if (objNum - 1 > 0) {
                        s32 v17 = 0;
                        s32 v18 = objNum - 1;
                        do {
                            v18--;
                            field<s32>(p7, v17 * 4) = (s32)((u8*)p7 + v17 * 4 + 0x8);
                            v17 += 2;
                        } while (v18 != 0);
                    }
                    field<s32>(p7, objNum * 8 - 0x8) = 0;
                    streetPassObjPattern->mWork = p7;
                    ((sead::PtrArrayImpl*)streetPassObjPattern)->setBuffer(objNum, (u8*)p7 + objNum * 8);
                }
            }
            s32 j = 0;
            s32 size7 = ((al::ByamlIter*)((s32)be0 + 0x38))->getSize();
            if (size7 > 0) {
                do {
                    new ((void*)((s32)be0 + 8)) al::ByamlIter();
                    ((al::ByamlIter*)((s32)be0 + 0x38))->tryGetIterByIndex((al::ByamlIter*)((s32)be0 + 8), j);
                    if (free->mPtrNum >= free->mPtrNumMax) {
                        free2 = NULL;
                    } else {
                        free2 = free->mFree;
                        StreetPassObjPattern* streetPassObjPattern2 = free;
                        if (free2) {
                            free->mFree = (StreetPassObjInfo*)free2->mType;
                            free2->mType = NULL;
                            free2->mReward = 0;
                        }
                        s32 ptrNum2 = streetPassObjPattern2->mPtrNum;
                        if (ptrNum2 < streetPassObjPattern2->mPtrNumMax) {
                            streetPassObjPattern2->mPtrs[ptrNum2] = free2;
                            free->mPtrNum = streetPassObjPattern2->mPtrNum + 1;
                        }
                    }
                    free2->mType = NULL;
                    free2->mReward = 0;
                    ((al::ByamlIter*)((s32)be0 + 8))->tryGetStringByKey(&free2->mType, "Type");
                    ((al::ByamlIter*)((s32)be0 + 8))->tryGetIntByKey(&free2->mReward, "Reward");
                    j++;
                    size9 = ((al::ByamlIter*)((s32)be0 + 0x38))->getSize();
                } while (size9 > j);
            }
            i++;
            size11 = ((al::ByamlIter*)((s32)be0 + 0x50))->getSize();
        } while (size11 > i);
    }
    s32 k = 0;
    s32 linkNum = al::calcLinkChildNum(info);
    if (linkNum > 0) {
        do {
            new ((void*)((s32)be0 + 0x68)) al::ByamlIter();
            al::getLinksInfoByIndex((al::ByamlIter*)((s32)be0 + 0x68), info, k);
            new (be0) al::ActorInitInfo();
            al::initActorInitInfo((al::ActorInitInfo*)be0, (al::ByamlIter*)((s32)be0 + 0x68), info);
            bool v35 = al::isObjectName(*(al::ByamlIter*)((s32)be0 + 0x68), "StreetPassObj1");
            if (v35) {
                objIndex = 0;
            } else {
                bool v38 = al::isObjectName(*(al::ByamlIter*)((s32)be0 + 0x68), "StreetPassObj2");
                if (v38) {
                    objIndex = 1;
                } else {
                    bool v40 = al::isObjectName(*(al::ByamlIter*)((s32)be0 + 0x68), "StreetPassObj3");
                    if (v40) {
                        objIndex = 2;
                    } else {
                        bool v42 = al::isObjectName(*(al::ByamlIter*)((s32)be0 + 0x68), "StreetPassObj4");
                        if (!v42) goto L22F;
                        objIndex = 3;
                    }
                }
            }
            patterns2 = mPatterns;
            patternIndex = mPatternIndex;
            ptrNum3 = patterns2->mPtrNum;
            streetPassObjPattern3 = (u32)ptrNum3 > (u32)patternIndex ? patterns2->mPtrs[patternIndex] : NULL;
            enemyName = ((u32)streetPassObjPattern3->mPtrNum > (u32)objIndex ? streetPassObjPattern3->mPtrs[objIndex] : NULL)->mType;
            streetPassObjPattern4 = (u32)ptrNum3 > (u32)patternIndex ? patterns2->mPtrs[patternIndex] : NULL;
            reward = ((u32)streetPassObjPattern4->mPtrNum > (u32)objIndex ? streetPassObjPattern4->mPtrs[objIndex] : NULL)->mReward;
            if (enemyName && !al::isEqualString(enemyName, "")) {
                bool v44 = al::isEqualString(enemyName, "KuriboTower");
                if (!v44) {
                    bool v46 = al::isEqualString(enemyName, "KuriboTailSearch");
                    if (!v46) {
                        void* creator = ((al::ActorFactory*)((s32)be0 + 0x70))->findCreator(enemyName);
                        field<s32>(be0, 0x38) = (s32)creator;
                        if (creator) {
                            s32 m = 0;
                            s32 enemyLinkNum = al::calcLinkChildNum(*(al::ActorInitInfo*)be0);
                            if (enemyLinkNum > 0) {
                                for (;;) {
                                    bool v52 = al::isEqualString(enemyName, al::getLinksActorObjectName(*(al::ActorInitInfo*)be0, m));
                                    if (v52) break;
                                    m++;
                                    s32 v54 = al::calcLinkChildNum(*(al::ActorInitInfo*)be0);
                                    if (v54 <= m) goto L21E;
                                }
                                bool v56 = al::isEqualString(enemyName, "TentenGenerator");
                                if (!v56) {
                                    al::LiveActor* liveActor = (al::LiveActor*)((s32 (*)(s32))field<s32>(be0, 0x38))((s32)enemyName);
                                    liveActor2 = liveActor;
                                    al::initLinksActor(liveActor, *(al::ActorInitInfo*)be0, m);
                                } else {
                                    void* p9 = operator new(0x84);
                                    void* p10 = p9;
                                    if (!p10) {
                                        field<s32>(be0, 0x34) = (s32)p10;
                                    } else {
                                        new (p10) TentenGenerator("TentenGenerator");
                                        p9 = p10;
                                        field<s32>(be0, 0x34) = (s32)p9;
                                    }
                                    al::initLinksActor((al::LiveActor*)p9, *(al::ActorInitInfo*)be0, m);
                                    s32 n = 0;
                                    s32 tentenNum = ((TentenGenerator*)field<s32>(be0, 0x34))->getTentenNum();
                                    if (tentenNum > 0) {
                                        do {
                                            sead::PtrArrayImpl* targets = mTargets;
                                            al::LiveActor* tenten = ((TentenGenerator*)field<s32>(be0, 0x34))->getTenten(n);
                                            s32 ptrNum4 = targets->mPtrNum;
                                            if (ptrNum4 < targets->mPtrNumMax) {
                                                targets->mPtrs[ptrNum4] = tenten;
                                                targets->mPtrNum++;
                                            }
                                            n++;
                                            tentenNum2 = ((TentenGenerator*)field<s32>(be0, 0x34))->getTentenNum();
                                        } while (tentenNum2 > n);
                                    }
                                    liveActor2 = (al::LiveActor*)field<s32>(be0, 0x34);
                                }
                                if (liveActor2) goto L224;
                            }
                        L21E:;
                            liveActor3 = (al::LiveActor*)((s32 (*)(s32))field<s32>(be0, 0x38))((s32)enemyName);
                            liveActor2 = liveActor3;
                            al::initCreateActorWithPlacementInfo(liveActor3, *(al::ActorInitInfo*)be0);
                        L224:;
                            if (reward != 0) {
                                sead::PtrArrayImpl* targets2 = mTargets;
                                s32 ptrNum5 = targets2->mPtrNum;
                                if (targets2->mPtrNumMax > ptrNum5) {
                                    targets2->mPtrs[ptrNum5] = liveActor2;
                                    targets2->mPtrNum++;
                                }
                            }
                        }
                    } else {
                        KuriboTailSearch* tailSearch = new KuriboTailSearch("KuriboTailSearch");
                        void* p12 = tailSearch;
                        al::initCreateActorWithPlacementInfo((al::LiveActor*)tailSearch, *(al::ActorInitInfo*)be0);
                        ((KuriboTailSearch*)p12)->startWaitSpin();
                        sead::Vector3f* vector3f = &al::getGravity((al::LiveActor*)p12);
                        f32 x73 = -vector3f->z;
                        f32 x74 = -vector3f->y;
                        field<f32>(be0, 0x34) = -vector3f->x;
                        field<f32>(be0, 0x38) = x74;
                        field<f32>(be0, 0x3C) = x73;
                        sead::Vector3f* vector3f2 = &al::getTrans((al::LiveActor*)p12);
                        ((sead::Vector3f*)((s32)be0 + 0x90))->setSub(*vector3f2, *al::getSceneCameraPos());
                        copy<3>((void*)((s32)be0 + 0x7C), (void*)((s32)be0 + 0x90));
                        al::makeQuatUpFront((sead::Quatf*)((s32)be0 + 0xA0), *(sead::Vector3f*)((s32)be0 + 0x34), *(sead::Vector3f*)((s32)be0 + 0x7C));
                        al::updatePoseQuat((al::LiveActor*)p12, *(sead::Quatf*)((s32)be0 + 0xA0));
                        sead::PtrArrayImpl* targets3 = mTargets;
                        s32 ptrNum6 = targets3->mPtrNum;
                        if (ptrNum6 < targets3->mPtrNumMax) {
                            targets3->mPtrs[ptrNum6] = p12;
                            targets3->mPtrNum++;
                        }
                    }
                } else {
                    KuriboTower* tower = new KuriboTower("KuriboTower");
                    void* p14 = tower;
                    field<s32>(tower, 0x68) = 2;
                    al::initCreateActorWithPlacementInfo((al::LiveActor*)tower, *(al::ActorInitInfo*)be0);
                    s32 towerStack = field<s32>(p14, 0x64);
                    s32 childIndex = 0;
                    if (towerStack != 0 && field<s32>(towerStack, 0x28) + 1 > 0) {
                        do {
                            sead::PtrArrayImpl* targets4 = mTargets;
                            al::LiveActor* child = ((KuriboTower*)p14)->getChild(childIndex);
                            s32 ptrNum7 = targets4->mPtrNum;
                            if (targets4->mPtrNumMax > ptrNum7) {
                                targets4->mPtrs[ptrNum7] = child;
                                targets4->mPtrNum++;
                            }
                            childNum = field<s32>(p14, 0x64);
                            childIndex++;
                            if (childNum != 0) childNum = field<s32>(childNum, 0x28) + 1;
                        } while (childNum > childIndex);
                    }
                }
            }
        L22F:;
            k++;
            v83 = al::calcLinkChildNum(info);
        } while (v83 > k);
    }
    if (mTargets->mPtrNum != 0) {
        mIsOneUp = rp::isMysteryBoxReceived();
        rp::initItemPopCoin(this, info, 0xF);
        rp::initItemCoinCollect(this, info);
        CoinPopUpGatheringObserver* coinObserver = new CoinPopUpGatheringObserver(0xF);
        mCoinObserver = coinObserver;
        vcall<void>(coinObserver, 0x4, (s32)&info);
        if (mIsOneUp) {
            s32 targetIndex = 0;
            for (;;) {
                sead::PtrArrayImpl* targets5 = mTargets;
                void** ptrNum8 = (void**)targets5->mPtrNum;
                void** p16 = ptrNum8;
                s32 v93 = targetIndex;
                if ((s32)p16 <= v93) break;
                if ((u32)(s32)p16 > (u32)v93) ptrNum8 = targets5->mPtrs;
                rp::initItemOneUp((u32)(s32)p16 > (u32)v93 ? (al::LiveActor*)ptrNum8[targetIndex] : NULL, info, 1);
                targetIndex++;
            }
        }
        copy<2>((void*)((s32)be0 + 0x28), (void*)data_003BF438);
        field<s32>(be0, 0x20) = (s32)data_003D5B9C;
        field<s32>(be0, 0x24) = (s32)this;
        s32 v96 = data_003BF430;
        s32 v97 = data_003BF434;
        field<s32>(be0, 0x58) = (s32)data_003D5B9C;
        field<s32>(be0, 0x5C) = (s32)this;
        field<s32>(be0, 0x60) = v96;
        field<s32>(be0, 0x64) = v97;
        bool isListening = al::listenStageSwitchOnOffAppear(&((al::IUseStageSwitch&)*this), *(al::FunctorBase*)((s32)be0 + 0x58), *(al::FunctorBase*)((s32)be0 + 32));
        if (!isListening) {
            makeActorAppeared();
            return;
        }
    }
    makeActorDead();
}

void StreetPassObj::kill()
{
    CoinPopUpGatheringObserver* coinObserver = mCoinObserver;
    coinObserver->kill();
    al::LiveActor::kill();
}

void StreetPassObj::appear()
{
    al::LiveActor::appear();
    CoinPopUpGatheringObserver* coinObserver = mCoinObserver;
    coinObserver->appear();
}

void StreetPassObj::control()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Quatf quatf;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    s32 ptrNum;
    s32 i = 0;
    s32 v = i;
    for (;;) {
        sead::PtrArrayImpl* targets = mTargets;
        ptrNum = targets->mPtrNum;
        s32 v2 = i;
        if (ptrNum <= v2) break;
        void* target = (u32)ptrNum > (u32)v2 ? targets->mPtrs[i] : NULL;
        if (field<s8>(target, 0x54) == 0) {
            i++;
        } else {
            if (mIsOneUp) {
                al::calcFrontDir(&vector, (al::LiveActor*)target);
                sead::Vector3f* vector3f = &al::getGravity((al::LiveActor*)target);
                f32 x9 = -vector3f->z;
                f32 x10 = -vector3f->y;
                vector2.x = -vector3f->x;
                vector2.y = x10;
                vector2.z = x9;
                al::makeQuatUpFront(&quatf, vector2, vector);
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyItemAppearLight");
                rp::appearOneUpPopUpForward((al::LiveActor*)target, al::getTrans((al::LiveActor*)target), quatf);
                al::rotateQuatYDirDegree(&quatf, quatf, 360.0f);
            }
            mTargets->erase(i, 1);
        }
    }
    if (ptrNum == 0) {
        rp::validatePopCoin();
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyCollectCoinAppear");
        sead::Vector3f* vector3f2 = &al::getGravity(this);
        f32 x35 = -vector3f2->y;
        f32 x36 = -vector3f2->z;
        vector4.x = -vector3f2->x;
        vector4.y = x35;
        vector4.z = x36;
        sead::Vector3f* vector3f3 = &al::getTrans(this);
        IUseCoinObserver* coinObserver = (IUseCoinObserver*)(void*)mCoinObserver;
        sead::Vector3f* vector3f4 = vector3f3;
        if (coinObserver) coinObserver = (IUseCoinObserver*)((u8*)coinObserver + 0x60);
        rp::appearPopCoinsToTarget(this, coinObserver, *vector3f4, vector4, 0.2f, 0xF, v);
        f32 farthestDistance = -3.40282347e38f;
        sead::Vector3f* vector3f5 = &al::getTrans(this);
        s32 farthestIndex = -1;
        for (s32 j = 0; j < 4; j++) {
            sead::Vector3f* vector3f6 = &rp::getPlayerPos();
            sead::Vector3f* offset = &sStreetPassCoinPositions[j];
            f32 diffX = vector3f6->x - offset->x;
            f32 diffY = vector3f6->y - offset->y;
            f32 diffZ = vector3f6->z - offset->z;
            f32 distance = __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ);
            if (farthestDistance < distance) {
                farthestDistance = distance;
                farthestIndex = j;
            }
        }
        vector3.setAdd(*vector3f5, sStreetPassCoinPositions[farthestIndex]);
        y = vector3.y;
        z = vector3.z;
        vector5.x = vector3.x;
        vector5.y = y;
        vector5.z = z;
        rp::appearCoinCollectBound(this, vector5);
        kill();
        rp::invalidatePopCoin();
    }
}

StreetPassObj::StreetPassObj(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTargets = NULL;
    mPatternIndex = -1;
    mIsOneUp = false;
    mCoinObserver = NULL;
}

s32 TentenGenerator::getTentenNum()
{
    return mTentenGroup->mActorNum;
}

al::LiveActor* TentenGenerator::getTenten(s32 index)
{
    return mTentenGroup->mActors[index];
}

void rp::validatePopCoin()
{
    field<u8>(al::getSceneObj(cSceneObjId_ItemDirector), 0x50) = 1;
}

void rp::invalidatePopCoin()
{
    field<u8>(al::getSceneObj(cSceneObjId_ItemDirector), 0x50) = 0;
}

void rp::appearPopCoinsToTarget(al::LiveActor* actor, IUseCoinObserver* target, const sead::Vector3f& trans, const sead::Vector3f& dir, f32 range, s32 num, bool isCountUp)
{
    s32 b68[4];
    sead::Vector3f vector2;
    sead::Vector3f vector;
    for (s32 i = 0; i < num; i++) {
        al::getRandomVector(&vector, range);
        ((sead::Vector3f*)b68)->setAdd(dir, vector);
        copy<3>(&vector2, b68);
        if (al::normalizeOrZero(&vector2)) {
            vector2.x = sead::Vector3f::ey.x;
            vector2.y = flt((s32)data_004305D8);
            vector2.z = data_004305DC;
        }
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainPopCoin(actor)) {
            CoinPopUp* popCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
            field<s32>(b68, 0xC) = (s32)popCoin;
            popCoin->appearPopUp(trans, vector2, isCountUp);
            field<s32>(field<s32>(b68, 0xC), 0x68) = (s32)target;
        }
    }
}

al::LiveActor* KuriboTower::getChild(s32 index)
{
    KuriboTowerChild* children;
    if (index >= 0) {
        KuriboTowerStack* stack = mStack;
        if (index < stack->mTopIndex + 1) {
            children = stack->mChildren[index];
            return children;
        }
    }
    children = NULL;
    return children;
}
