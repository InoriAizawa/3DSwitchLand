#pragma once

#include "Library/Sead/CtrFileDevice.hpp"

namespace sead { class CtrRomFileDevice; }

// 0x54 bytes, as far as is known
class sead::CtrRomFileDevice : public sead::CtrFileDevice
{
public:
    CtrRomFileDevice();
    ~CtrRomFileDevice(); // 002DB2A0
    virtual const char* getArchiveName(); // 0036E140 v50

};
