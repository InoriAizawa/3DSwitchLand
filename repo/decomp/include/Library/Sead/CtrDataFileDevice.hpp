#pragma once

#include "Library/Sead/CtrFileDevice.hpp"

namespace sead { class CtrDataFileDevice; }

// 0x54 bytes, as far as is known
class sead::CtrDataFileDevice : public sead::CtrFileDevice
{
public:
    CtrDataFileDevice();
    ~CtrDataFileDevice(); // 002E00E4
    virtual const char* getArchiveName(); // 0036E694 v50

};
