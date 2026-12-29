#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class BlindCloud;
class BlindCloudNrvMove;
struct S_00117BEC;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_00117BEC
{
    BlindCloud* unk0; // 0
};

// 0x4 bytes, as far as is known
class BlindCloudNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00117BEC v00
    virtual const char* getActionName(); // 003509A8 v08

};
