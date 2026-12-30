#pragma once

#include "System/Heap.hpp"

namespace sead { class ResourceMgrDisposer; }

// 0x10 bytes, as far as is known
class sead::ResourceMgrDisposer : public sead::IDisposer
{
public:
    ~ResourceMgrDisposer(); // 002DA284

};

extern sead::ResourceMgrDisposer* sResourceMgrDisposer;
