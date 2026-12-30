u32 al::KCollisionServer::checkSphereForPlayer(const sead::Vector3f& position, u32 maxHitNum, al::KCHitInfoBuffer* hitInfos, f32 radius)
{
    s32 distance;
    s32 location[2];
    s32 blockPos[15];
    sead::Vector3u areaMin;
    sead::Vector3u areaMax;
    sead::Vector3f boxMin;
    sead::Vector3f boxMax;
    s32 b4c[4];
    f32 z;
    u16 p22;
    s32 v15;
    u32 v16;
    s32 v17;
    u32 v18;
    s32 v19;
    u32 z2;
    (f32&)distance = 0.0f;
    field<u8>(location, 0x0) = 0;
    boxMax.x = position.x + radius;
    boxMax.y = position.y + radius;
    boxMax.z = position.z + radius;
    boxMin.x = position.x - radius;
    boxMin.y = position.y - radius;
    z = position.z;
    field<s32>(blockPos, 0x1C) = 0;
    field<s32>(blockPos, 0x14) = 0;
    s32 prevBlock = 0;
    boxMin.z = z - radius;
    s32 v2 = calcBlockArea(&areaMin, &areaMax, boxMin, boxMax);
    if (v2 != 0) {
        field<s32>(blockPos, 0x8) = areaMin.z;
        field<s32>(blockPos, 0x38) = (s32)location;
        do {
            field<s32>(blockPos, 0x4) = areaMin.y;
            field<s32>(blockPos, 0xC) = 0xF4240;
            do {
                u32 x3 = areaMin.x;
                s32 stepY = 0xF4240;
                field<s32>(blockPos, 0x10) = 0;
                field<s32>(blockPos, 0x0) = x3;
                do {
                    u16* block = searchBlock((s32*)b4c, *(sead::Vector3u*)blockPos);
                    s32 blockSize = lsl(1, b4c[0]);
                    s32 restZ = blockSize - (field<s32>(blockPos, 0x8) & blockSize - 1);
                    s32 restX = blockSize - (field<s32>(blockPos, 0x0) & blockSize - 1);
                    s32 v8 = field<s32>(blockPos, 0x10);
                    s32 restY = blockSize - (field<s32>(blockPos, 0x4) & blockSize - 1);
                    if (field<s32>(blockPos, 0xC) > restZ) field<s32>(blockPos, 0xC) = restZ;
                    if (stepY > restY) stepY = restY;
                    if (restY > v8 && block[1] != 0) {
                        field<s32>(blockPos, 0x1C) = (s32)block;
                        field<s32>(blockPos, 0x10) = restY;
                    }
                    if (prevBlock == 0 || (u32)(s32)block != (u32)prevBlock) {
                        u16* prismIndex = &block[1];
                        if (block[1] != 0) {
                            do {
                                al::KCPrismData* prism = &mHeader->mPrisms[*prismIndex];
                                if (!(prism->mHeight <= 0.0f)) {
                                    s32 count = hitInfos->mCount;
                                    s32 hitIndex = 0;
                                    for (;;) {
                                        al::KCHitInfoBuffer* kCHitInfoBuffer = hitInfos;
                                        al::KCHitInfoBuffer* kCHitInfoBuffer2 = hitInfos;
                                        if (kCHitInfoBuffer == kCHitInfoBuffer2) {
                                            kCHitInfoBuffer = (al::KCHitInfoBuffer*)hitIndex;
                                            kCHitInfoBuffer2 = (al::KCHitInfoBuffer*)count;
                                        }
                                        if (kCHitInfoBuffer == kCHitInfoBuffer2) break;
                                        s32 capacity = hitInfos->mCapacity;
                                        s32 bufferIndex = hitInfos->mHead + hitIndex;
                                        if (capacity <= bufferIndex) bufferIndex -= capacity;
                                        if (hitInfos->mBuffer[bufferIndex].mPrism == prism) break;
                                        hitIndex++;
                                    }
                                    if (hitInfos == hitInfos && hitIndex == count && hitSphereForPlayer(prism, position, (f32*)&distance, radius, (CollisionLocation*)field<s32>(blockPos, 0x38)) && maxHitNum > (u32)field<s32>(blockPos, 0x14)) {
                                        s32 count2 = hitInfos->mCount;
                                        s32 capacity2 = hitInfos->mCapacity;
                                        if (count2 < capacity2) {
                                            hitInfos->mCount = count2 + 1;
                                            s32 newIndex = count2 + hitInfos->mHead;
                                            if (newIndex >= capacity2) newIndex -= capacity2;
                                            al::KCHitInfo* hitInfo = &hitInfos->mBuffer[newIndex];
                                            f32 distance2 = flt(distance);
                                            s32 v14 = field<s32>(location, 0x0);
                                            hitInfo->mPrism = prism;
                                            hitInfo->mDistance = distance2;
                                            field<s32>(hitInfo, 0x8) = v14;
                                        }
                                        field<s32>(blockPos, 0x14)++;
                                    }
                                }
                                p22 = prismIndex[1];
                                prismIndex = &prismIndex[1];
                            } while (p22 != 0);
                        }
                    }
                    v15 = field<s32>(blockPos, 0x0) + restX;
                    v16 = areaMax.x;
                    field<s32>(blockPos, 0x0) = v15;
                } while ((u32)v15 <= v16);
                prevBlock = field<s32>(blockPos, 0x1C);
                v17 = field<s32>(blockPos, 0x4) + stepY;
                v18 = areaMax.y;
                field<s32>(blockPos, 0x4) = v17;
            } while ((u32)v17 <= v18);
            v19 = field<s32>(blockPos, 0xC) + field<s32>(blockPos, 0x8);
            z2 = areaMax.z;
            field<s32>(blockPos, 0x8) = v19;
        } while ((u32)v19 <= z2);
        v2 = field<s32>(blockPos, 0x14);
    }
    return v2;
}
