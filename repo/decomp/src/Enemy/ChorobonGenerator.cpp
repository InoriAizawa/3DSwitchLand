#include "Enemy/ChorobonGenerator.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Chorobon.hpp"
#include "Enemy/ChorobonItemType.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/Coin.hpp"
#include "Item/FireFlower.hpp"
#include "Item/KinokoSuper.hpp"
#include "Item/SuperLeaf.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BlockEmpty.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RailDrawer.hpp"
#include "MapObj/Rope.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D6700[];
extern f32 sChorobonItemOffsetY[6];
extern f32 sChorobonItemInterval[6];

void ChorobonGenerator::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    for (s32 i = 0; mChorobonGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mChorobonGroup->mActors[i];
        actors->makeActorAppeared();
    }
}

void ChorobonGenerator::init(const al::ActorInitInfo& info)
{
    s32 string7[2];
    s32 string6[2];
    s32 string5[2];
    s32 string4[2];
    sead::Vector3f itemOffset;
    s32 string3[2];
    sead::Vector3f shadowSize;
    sead::Vector3f itemTrans;
    sead::Vector3f vector2;
    s32 string2[2];
    const char* objectName;
    s32 string[2];
    sead::Vector3f vector;
    sead::Quatf quat;
    sead::Vector3f front;
    void* item;
    void* blockEmpty_;
    void* coin_;
    void* chorobon_;
    sead::Vector3f* gravity;
    f32 x68;
    f32 x69;
    f32 y;
    s32 nextIndex;
    f32 interval;
    f32 z;
    al::initExecutorEnemyMovement(this, info);
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 64);
    al::tryGetArg0(&mChorobonNum, info);
    if (al::tryGetArg1(&mInterval, info)) mInterval *= 0.1f;
    if (al::tryGetArg2(&mMoveSpeed, info)) mMoveSpeed *= 0.1f;
    al::tryGetArg3(&mIsDrawRail, info);
    al::tryGetArg4((s32*)&mItemType, info);
    al::tryGetArg5(&mItemStartIndex, info);
    al::tryGetArg6(&mItemEndIndex, info);
    al::tryGetArg7(&mShadowLength, info);
    initRailKeeper(info);
    al::initRailClippingInfo(&mClippingCenter, this, 100.0f, 100.0f);
    if (mIsDrawRail) {
        void* railDrawer_ = operator new(0x6C);
        if (railDrawer_) {
            new (((sead::SafeString*)string2)) sead::SafeString("RailDrawer");
            new (railDrawer_) RailDrawer((*(sead::SafeString*)string2));
        }
        mRailDrawer = (RailDrawer*)railDrawer_;
        vcall<void>(railDrawer_, 0x4, (s32)&info);
    }
    objectName = NULL;
    if (al::tryGetObjectName(&objectName, info) && !al::isEqualString(objectName, "ChorobonGenerator") && al::isEqualString(objectName, "Chorobon_BlockEmpty_Chorobon")) {
        mChorobonNum = 3;
        mItemStartIndex = 1;
        mItemType = cChorobonItemType_BlockEmpty;
        mItemEndIndex = 1;
    }
    void* group = operator new(0x14);
    if (group) {
        new (group) al::LiveActorGroup("ChorobonGroup", mChorobonNum);
        field<s32>(group, 0x0) = (s32)data_003D6700;
    }
    mChorobonGroup = (al::LiveActorGroup*)group;
    for (s32 i = 0; mChorobonNum > i; i++) {
        ChorobonItemType itemType = mItemType;
        void* actor = NULL;
        if (itemType >= cChorobonItemType_KinokoSuper) {
            s32 v37 = i;
            s32 v38 = mItemStartIndex;
            if (v38 == v37 || (v38 <= v37 && v37 <= mItemEndIndex)) {
                switch (itemType) {
                case cChorobonItemType_KinokoSuper:
                    item = operator new(0x6C);
                    if (item) {
                        new (((sead::SafeString*)string3)) sead::SafeString("KinokoSuper");
                        new (item) KinokoSuper((*(sead::SafeString*)string3));
                    }
                    break;
                case cChorobonItemType_FireFlower:
                    item = operator new(0x6C);
                    if (item) {
                        new (((sead::SafeString*)string4)) sead::SafeString("FireFlower");
                        new (item) FireFlower((*(sead::SafeString*)string4));
                    }
                    break;
                case cChorobonItemType_SuperLeaf:
                    item = operator new(0x6C);
                    if (item) {
                        new (((sead::SafeString*)string5)) sead::SafeString("SuperLeaf");
                        new (item) SuperLeaf((*(sead::SafeString*)string5));
                    }
                    break;
                case cChorobonItemType_BlockEmpty:
                    item = operator new(0x70);
                    blockEmpty_ = item;
                    if (blockEmpty_) {
                        new (((sead::SafeString*)string6)) sead::SafeString("BlockEmpty");
                        new (blockEmpty_) BlockEmpty((*(sead::SafeString*)string6));
                        item = blockEmpty_;
                    }
                    break;
                case cChorobonItemType_Coin:
                    coin_ = operator new(0xA0);
                    if (!coin_) goto LEF;
                    new (coin_) Coin("Coin");
                    actor = coin_;
                    goto LFC;
                case cChorobonItemType_SuperLeafSpecial:
                    item = operator new(0x6C);
                    if (item) {
                        new (((sead::SafeString*)string7)) sead::SafeString("SuperLeafSpecial");
                        new (item) SuperLeafSpecial((*(sead::SafeString*)string7));
                    }
                    break;
                default:
                    goto LEF;
                }
                actor = item;
                goto LFC;
            LEF:;
                actor = NULL;
            LFC:;
                if (mItemType == cChorobonItemType_BlockEmpty) {
                    vcall<void>(actor, 0x4, (s32)&info);
                    goto L136;
                }
                al::initCreateActorNoPlacementInfo((al::LiveActor*)actor, info);
                goto L136;
            }
        }
        chorobon_ = operator new(0x74);
        if (chorobon_) {
            new (((sead::SafeString*)string)) sead::SafeString("Chorobon");
            new (chorobon_) Chorobon((*(sead::SafeString*)string));
            actor = chorobon_;
        }
        field<s32>(actor, 0x64) = (s32)this;
        field<f32>(actor, 0x60) = 0.0f;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)actor, info);
        al::tryGetQuat(&quat, info);
        al::calcFrontDirByQuat(&front, quat);
        gravity = &al::getGravity((al::LiveActor*)actor);
        x68 = -gravity->y;
        x69 = -gravity->z;
        vector.x = -gravity->x;
        vector.y = x68;
        vector.z = x69;
        al::makeQuatFrontUp(al::getQuatPtr((al::LiveActor*)actor), front, vector);
    L136:;
        if (mShadowLength > 0.0f) {
            sead::Vector3f* vector3f2 = al::getShadowSize((al::LiveActor*)actor, "Body");
            f32 x110 = vector3f2->x;
            y = vector3f2->y;
            shadowSize.z = vector3f2->z;
            shadowSize.x = x110;
            shadowSize.y = y;
            shadowSize.y = mShadowLength;
            al::setShadowSize((al::LiveActor*)actor, "Body", shadowSize);
        }
        vcall<void>(actor, 0x18);
        al::LiveActorGroup* chorobonGroup = mChorobonGroup;
        chorobonGroup->registerActor((al::LiveActor*)actor);
    }
    al::LiveActorGroup* chorobonGroup2 = mChorobonGroup;
    s32 j = 0;
    mHeadActor = *chorobonGroup2->mActors;
    if (chorobonGroup2->mActorNum > 0) {
        do {
            al::LiveActor* railActor = mChorobonGroup->mActors[j];
            railActor->initRailKeeper(info);
            f32 railCoord = 0.0f;
            s32 index = mChorobonGroup->mActorNum - 2;
            if (index >= j) {
                ChorobonItemType itemType2 = mItemType;
                do {
                    if (itemType2 > cChorobonItemType_None) {
                        s32 v68 = mItemStartIndex;
                        s32 v69 = index;
                        if (v68 == v69 || (v68 <= v69 && index <= mItemEndIndex)) goto L180;
                    }
                    nextIndex = index + 1;
                    if (nextIndex >= 0 && itemType2 > cChorobonItemType_None) {
                        s32 v71 = mItemStartIndex;
                        if (v71 == nextIndex || (v71 <= nextIndex && nextIndex <= mItemEndIndex)) goto L180;
                    }
                    interval = mInterval;
                    goto L184;
                L180:;
                    interval = sChorobonItemInterval[itemType2];
                L184:;
                    index--;
                    railCoord = interval + railCoord;
                } while (index >= j);
            }
            al::calcRailPosAtCoord(&vector, railActor, railCoord);
            al::moveToNearestRail(railActor, vector);
            al::resetPosition(railActor);
            if (mItemType >= cChorobonItemType_KinokoSuper && mItemStartIndex == j) {
                sead::Vector3f* trans = &al::getTrans(railActor);
                f32 offsetY = sChorobonItemOffsetY[mItemType];
                itemOffset.x = 0.0f;
                itemOffset.y = offsetY;
                itemOffset.z = 0.0f;
                vector2.setAdd(*trans, itemOffset);
                f32 y2 = vector2.y;
                z = vector2.z;
                itemTrans.x = vector2.x;
                itemTrans.y = y2;
                itemTrans.z = z;
                al::setTrans(railActor, itemTrans);
            }
            j++;
        } while (mChorobonGroup->mActorNum > j);
    }
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void ChorobonGenerator::kill()
{
    al::LiveActor::kill();
    for (s32 i = 0; mChorobonGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mChorobonGroup->mActors[i];
        actors->makeActorDead();
    }
}

void ChorobonGenerator::control()
{
    sead::Vector3f itemTrans;
    sead::Vector3f offset;
    sead::Vector3f vector;
    for (s32 i = 0; mChorobonGroup->mActorNum > i; i++) {
        al::LiveActor* chorobon = mChorobonGroup->mActors[i];
        al::moveRail(chorobon, mMoveSpeed);
        al::syncRailTrans(chorobon);
        if (mItemType >= cChorobonItemType_KinokoSuper) {
            s32 startIndex = mItemStartIndex;
            if (startIndex == i || (startIndex < i && mItemEndIndex >= i)) {
                sead::Vector3f* vector3f = &al::getTrans(chorobon);
                f32 offsetY = sChorobonItemOffsetY[mItemType];
                offset.x = 0.0f;
                offset.y = offsetY;
                offset.z = 0.0f;
                vector.setAdd(*vector3f, offset);
                itemTrans = vector;
                al::setTrans(chorobon, itemTrans);
                ChorobonItemType itemType = mItemType;
                if ((itemType == cChorobonItemType_KinokoSuper || itemType == cChorobonItemType_SuperLeafSpecial) && !al::isSklAnimPlaying(chorobon, "Freeze", 0)) al::tryStartAction(chorobon, "Freeze");
            }
        }
    }
    bool isReachedEdge = al::isRailReachedEdge(mHeadActor);
    if (isReachedEdge) {
        bool isToRailEnd = al::isLoopRail(mHeadActor);
        al::LiveActorGroup* chorobonGroup = mChorobonGroup;
        mHeadActor = isToRailEnd ? chorobonGroup->mActors[chorobonGroup->mActorNum - 1] : *chorobonGroup->mActors;
        for (s32 j = 0; mChorobonGroup->mActorNum > j; j++) {
            al::reverseRail(mChorobonGroup->mActors[j]);
        }
    }
}

ChorobonGenerator::ChorobonGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mChorobonGroup = NULL;
    mChorobonNum = 3;
    mInterval = 80.0f;
    mMoveSpeed = 10.0f;
    mHeadActor = NULL;
    mRailDrawer = NULL;
    mIsDrawRail = false;
    mItemType = cChorobonItemType_None;
    mItemStartIndex = -1;
    mItemEndIndex = -1;
    mClippingCenter = *&sead::Vector3f::zero;
    mShadowLength = 0.0f;
}
