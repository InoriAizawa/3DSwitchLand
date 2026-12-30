#pragma once


void LMS_SetMemFuncs(void* allocFunc, void* freeFunc); // 002229D4

extern void* sMessageAllocFunc;
extern void* sMessageFreeFunc;
