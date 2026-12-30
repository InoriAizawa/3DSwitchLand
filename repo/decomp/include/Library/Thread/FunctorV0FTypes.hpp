#pragma once


namespace al { class FunctorV0F; }

// 0x8 bytes, as far as is known
class al::FunctorV0F
{
public:
    virtual void call(); // 0032F43C v00
    virtual al::FunctorV0F* clone(); // 0032F40C v04

    void* mFunc; // 4
};
