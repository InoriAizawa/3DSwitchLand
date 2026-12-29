#pragma once


namespace al { class Nerve; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 00336F64 v04

};
