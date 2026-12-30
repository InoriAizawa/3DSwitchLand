#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class GameDataHolder;

GameDataHolder* getGameDataHolder(); // 002913C4
void* newFromHeap(u32 size, sead::Heap* heap, s32 alignment); // 002913DC
