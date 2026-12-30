#include "Save/GameDataFileReset.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Enemy/WalkerWanderAreaTarget.hpp"
#include "Item/Collider.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Collision/ColliderCheckPos.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnVecOnPlane.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/RamReadStream.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "MapObj/CourseSelectWorldParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Stage/CourseType.hpp"
#include "System/GameSystem.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

CourseType CourseList::getCourseType(s32 serialIndex)
{
    WorldTable* worldTable = mWorldTable;
    s32 firstIndex = 0;
    s32 worldIndex = firstIndex;
    s32 worldNum = worldTable ? worldTable->mWorldNum : 0;
    if (worldNum > 0) {
        for (;;) {
            s32 courseNum = worldTable ? worldTable->mWorlds[worldIndex]->mCourseNum : 0;
            if (firstIndex <= serialIndex && serialIndex < firstIndex + courseNum) break;
            worldIndex++;
            firstIndex += courseNum;
            if (worldIndex >= worldNum) return cCourseType_Normal;
        }
        return worldTable->mWorlds[worldIndex]->mCourses[serialIndex + firstIndex * -1]->mType;
    }
    return cCourseType_Normal;
}

void sead::Stream::readU64(u64* value)
{
    s64 q1;
    sead::TextStreamFormat* format = mFormat;
    q1 = format->readU64(mSrc, field<u8>(this, 0xC));
    u64 low = (s32)q1;
    s32 high = (s32)(q1 >> 32);
    field<s32>(value, 0x0) = low;
    field<s32>(value, 0x4) = high;
}

void GameDataCommon::read(sead::Stream* stream)
{
    stream->readMemBlock(mFlags, 4);
    mMetMiiList->read((sead::RamReadStream*)stream);
    CourseRecordTable* courseRecords = mCourseRecords;
    s32 courseNum = courseRecords->mCourseNum;
    stream->readMemBlock(courseRecords->mMiis, courseNum * 0x60);
    stream->readMemBlock(courseRecords->mTimes, courseRecords->mCourseNum << 1);
    stream->readMemBlock((void*)mReserved, 32);
}

void sead::Stream::readMemBlock(void* buffer, u32 size)
{
    sead::TextStreamFormat* format = mFormat;
    format->readMemBlock(mSrc, (u8*)buffer, size);
}

void sead::Stream::readU8(u8* value)
{
    sead::TextStreamFormat* format = mFormat;
    *value = format->readU8(mSrc, field<u8>(this, 0xC));
}

void sead::Stream::readS8(s8* value)
{
    sead::TextStreamFormat* format = mFormat;
    *value = format->readS8(mSrc, field<u8>(this, 0xC));
}

void GameDataFile::clear()
{
    s32 worldIndex;
    s32 courseIndexInWorld;
    mCoinNum = 0;
    mPlayerLeft = 4;
    mPowerUp = 0;
    mCourseIndex = 0;
    mStockItem = 0;
    mTotalCoinNum = 0;
    mIsLuigi = false;
    mMysteryBoxOrder = 0;
    mPlayedMysteryBoxStageType = 0xFF;
    mMysteryBoxCoinFlags = 0;
    mMysteryBoxLongCoinFlags = 0;
    mMysteryBoxLongCoinFlags2 = 0;
    mPhotoFlags = 0;
    mFlags->clear();
    __aeabi_memclr(mMii, 0x60);
    mKinopioGameOverIndex = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    mCollectCoinNum = 0;
    for (s32 i = 0; mCourseNum > i; i++) {
        CourseType courseType_ = mCourseList->getCourseType(i);
        mCourseList->findWorldAndCourse(&worldIndex, &courseIndexInWorld, i);
        GameDataCourse* gameDataCourse = (u32)mCourseNum > (u32)i ? &mCourses[i] : NULL;
        gameDataCourse->mBestTime = 0;
        gameDataCourse->mState = 1;
        gameDataCourse->mFlags->clear();
        if (courseType_ == cCourseType_Dokan || courseType_ == cCourseType_Empty || courseType_ == cCourseType_Championship) {
            gameDataCourse->mState = 2;
            gameDataCourse->mFlags->on("\216\237\203\130\203\145\201\133\203\127\202\326\202\314\223\271\203\111\201\133\203\166\203\223" /* 次ステージへの道オープン */);
        }
        s32 collectCoinNum = mCourseList->getCollectCoinNum(i);
        if (collectCoinNum > 0) {
            gameDataCourse->mState = 0;
        } else {
            bool isSpecialWorld = mCourseList->isSpecialWorld(worldIndex);
            if (isSpecialWorld && !isLastWorld(worldIndex)) gameDataCourse->mFlags->on("\216\237\203\130\203\145\201\133\203\127\202\326\202\314\223\271\203\111\201\133\203\166\203\223" /* 次ステージへの道オープン */);
        }
        gameDataCourse->mMissNums[0] = 0;
        gameDataCourse->mMissNums[1] = 0;
        MysteryBoxData* mysteryBox = gameDataCourse->mMysteryBox;
        gameDataCourse->mGoalHeightRate = 0;
        if (!mysteryBox) {
            KinopioHousePresentData* kinopioHousePresent = gameDataCourse->mKinopioHousePresent;
            if (kinopioHousePresent) kinopioHousePresent->clear();
        } else {
            mysteryBox->clear();
        }
    }
    mReserved = 0;
    mMetMiiIndex = 0;
    mReserved2[0] = 0;
    mReserved2[1] = 0;
    mReserved2[2] = 0;
    mReserved2[3] = 0;
    mReserved2[4] = 0;
    mReserved2[5] = 0;
}

void NamedFlags::on(const char* name)
{
    s32 i;
    for (i = 0; mNum > i; i++) {
        if (al::isEqualString(mNames[i], name)) goto L13;
    }
    i = 0x1F;
L13:;
    mFlags |= lsl(1, i);
}

bool isMiiFilled(cfl::StoreData* mii)
{
    u8 firstByte = field<u8>(mii, 0x0);
    s32 byteIndex = 0;
    while (firstByte == 0) {
        byteIndex += 2;
        if (byteIndex >= 0x60) return false;
    }
    return true;
}

void GameDataFile::setMii(cfl::StoreData* mii)
{
    copyMemory(mMii, mii, 0x60);
}

void copyMemory(void* destination, void* source, s32 size)
{
    s32 blockNum;
    s32 sourceAlign = (s32)source & 3;
    s32 destinationAlign = (s32)destination & 3;
    if (sourceAlign == destinationAlign) {
        if ((size & 0xF) != 0) goto L6;
    } else if (sourceAlign != destinationAlign) {
        goto L6;
    }
    blockNum = (u32)size >> 4;
    if (blockNum == 0) return;
    for (;;) {
        f32 value0 = field<f32>(source, 0x0);
        blockNum--;
        f32 value1 = field<f32>(source, 0x4);
        f32 value2 = field<f32>(source, 0x8);
        f32 value3 = field<f32>(source, 0xC);
        source = (u8*)source + 0x10;
        field<f32>(destination, 0x0) = value0;
        field<f32>(destination, 0x4) = value1;
        field<f32>(destination, 0x8) = value2;
        field<f32>(destination, 0xC) = value3;
        destination = (u8*)destination + 0x10;
        if (blockNum == 0) return;
    }
L6:;
    if (sourceAlign != destinationAlign || (u32)size < 16) {
        if ((u32)size > 0x7FFFFFFF) {
            do {
                u8 unalignedByte = field<u8>(source, 0x0);
                source = (u8*)source + 0x1;
                size--;
                field<u8>(destination, 0x0) = unalignedByte;
                destination = (u8*)destination + 0x1;
            } while (size != 0);
            return;
        }
        if (size > 0) {
            s32 byteSource = (s32)((u8*)source + -0x1);
            s32 byteDestination = (s32)((u8*)destination + -0x1);
            if ((size & 1) != 0) {
                u8 oddByte = field<u8>(byteSource, 0x1);
                byteSource++;
                field<u8>(byteDestination, 0x1) = oddByte;
                byteDestination++;
            }
            s32 bytePairNum = size >> 1;
            if (bytePairNum != 0) {
                do {
                    bytePairNum--;
                    field<u8>(byteDestination, 0x1) = field<u8>(byteSource, 0x1);
                    u8 secondByte = field<u8>(byteSource, 0x2);
                    byteSource += 2;
                    field<u8>(byteDestination, 0x2) = secondByte;
                    byteDestination += 2;
                } while (bytePairNum != 0);
            }
        }
    } else {
        if (sourceAlign != 0) {
            s32 alignNum = (u8)(4 - sourceAlign);
            s32 carry = ((u32)sourceAlign >= 0);
            s32 alignRest = alignNum;
            while (alignRest != 0) {
                u8 alignByte = field<u8>(source, 0x0);
                source = (u8*)source + 0x1;
                alignNum = (u8)(alignNum - 1);
                carry = (carry != 0);
                alignRest = alignNum;
                size--;
                field<u8>(destination, 0x0) = alignByte;
                destination = (u8*)destination + 0x1;
            }
        }
        if ((u32)size <= 0x7FFFFFFF) {
            s32 negativeSize = -size + ((u32)(-size >> 0x1F) >> 0x1E);
            s32 wordNum = -(negativeSize >> 2);
            if (wordNum > 0) {
                s32 wordSource = (s32)((u8*)source + -0x4);
                s32 wordDestination = (s32)((u8*)destination + -0x4);
                if (negativeSize << 0x1D < 0) {
                    s32 oddWord = field<s32>(wordSource, 0x4);
                    wordSource += 4;
                    field<s32>(wordDestination, 0x4) = oddWord;
                    wordDestination += 4;
                }
                s32 wordPairNum = wordNum >> 1;
                if (wordPairNum != 0) {
                    do {
                        f32 firstWord = field<f32>(wordSource, 0x4);
                        wordSource += 8;
                        field<f32>(wordDestination, 0x4) = firstWord;
                        wordDestination += 8;
                        wordPairNum--;
                        field<f32>(wordDestination, 0x0) = field<f32>(wordSource, 0x0);
                    } while (wordPairNum != 0);
                }
                s32 roundedSize = size + ((u32)(size >> 0x1F) >> 0x1E);
                source = (u8*)source + (roundedSize & ~3);
                destination = (u8*)destination + (roundedSize & ~3);
                size = size + (-(roundedSize >> 2) << 2);
            }
        } else {
            do {
                s32 word = field<s32>(source, 0x0);
                source = (u8*)source + 0x4;
                size -= 4;
                field<s32>(destination, 0x0) = word;
                destination = (u8*)destination + 0x4;
            } while ((u32)size >= 4);
        }
        if (size != 0) {
            if ((u32)size > 0x7FFFFFFF) {
                do {
                    u8 lastByte = field<u8>(source, 0x0);
                    source = (u8*)source + 0x1;
                    size--;
                    field<u8>(destination, 0x0) = lastByte;
                    destination = (u8*)destination + 0x1;
                } while (size != 0);
                return;
            }
            if (size > 0) {
                s32 restSource = (s32)((u8*)source + -0x1);
                s32 restDestination = (s32)((u8*)destination + -0x1);
                if ((size & 1) != 0) {
                    u8 restOddByte = field<u8>(restSource, 0x1);
                    restSource++;
                    field<u8>(restDestination, 0x1) = restOddByte;
                    restDestination++;
                }
                s32 restPairNum = size >> 1;
                if (restPairNum != 0) {
                    do {
                        restPairNum--;
                        field<u8>(restDestination, 0x1) = field<u8>(restSource, 0x1);
                        u8 restSecondByte = field<u8>(restSource, 0x2);
                        restSource += 2;
                        field<u8>(restDestination, 0x2) = restSecondByte;
                        restDestination += 2;
                    } while (restPairNum != 0);
                }
            }
        }
    }
}

void WalkerStateWander::setWanderCenter(const sead::Vector3f& center)
{
    WalkerWanderArea* wanderArea = mWanderArea;
    f32 centerX = center.x;
    f32 centerY = center.y;
    wanderArea->mCenter.z = center.z;
    wanderArea->mCenter.x = centerX;
    wanderArea->mCenter.y = centerY;
}

bool rp::isNearPlayer(al::LiveActor* actor, f32 distance)
{
    sead::Vector3f* playerTrans = &al::getTrans(getPlayerActor());
    sead::Vector3f* trans = &al::getTrans(actor);
    f32 diffX = playerTrans->x - trans->x;
    f32 diffZ = playerTrans->z - trans->z;
    f32 diffY = playerTrans->y - trans->y;
    return __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ) < distance ? 1 : 0;
}

void al::walkAndTurnToDirection(al::LiveActor* actor, const sead::Vector3f& direction, bool isAlongGround, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree)
{
    al::walkAndTurnToDirection(actor, al::getFrontPtr(actor), direction, isAlongGround, moveAccel, gravity, moveFriction, turnSpeedDegree);
}

void al::walkAndTurnToDirection(al::LiveActor* actor, sead::Vector3f* front, const sead::Vector3f& direction, bool isAlongGround, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree)
{
    sead::Vector3f moveDir;
    sead::Vector3f down;
    sead::Vector3f negativeNormal;
    f32 turnCos = cosF(turnSpeedDegree * 0.017453292f);
    al::turnVecToVecCosOnPlane(front, direction, al::getGravity(actor), turnCos);
    if (isAlongGround) {
        if (!al::isCollidedGround(actor)) {
            sead::Vector3f* gravityDir = &al::getGravity(actor);
            f32 gravityX = gravityDir->x;
            f32 gravityY = gravityDir->y;
            down.z = gravityDir->z;
            down.x = gravityX;
            down.y = gravityY;
        } else {
            negativeNormal.setMul(al::getOnGroundNormal(actor, 0), -1.0f);
            down = negativeNormal;
        }
        sead::Vector3f* frontPtr = al::getFrontPtr(actor);
        al::verticalizeVec(frontPtr, down, *frontPtr);
        al::normalize(al::getFrontPtr(actor));
    }
    al::tryNormalize(&moveDir, *front);
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* moveVelocity = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    moveVelocity->setMulAdd(moveAccel, moveDir, *moveVelocity);
    if (!al::isOnGround(actor, 3)) {
        al::ActorPoseKeeperBase* gravityPoseKeeper = actor->mPoseKeeper;
        sead::Vector3f* fallVelocity = (sead::Vector3f*)vcall<s32>(gravityPoseKeeper, 0x20);
        fallVelocity->setMulAdd(gravity, al::getGravity(actor), *fallVelocity);
    }
    al::ActorPoseKeeperBase* frictionPoseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocity = (sead::Vector3f*)vcall<s32>(frictionPoseKeeper, 0x20);
    velocity->setMul(*velocity, moveFriction);
}

bool al::isCollidedWall(al::LiveActor* actor)
{
    return actor->mCollider->mWallDepth >= 0.0f ? 1 : 0;
}
