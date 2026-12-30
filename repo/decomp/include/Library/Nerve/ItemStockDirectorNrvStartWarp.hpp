#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class ButtonItemStockNrvUse;
class ItemStockDirectorNrvStartWarp;
class PlayerPuppet;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ItemStockDirectorNrvStartWarp : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00368F3C v00

};

namespace rp { void startPatapataWingWarp(PlayerPuppet* puppet); } // 001718CC
namespace rp { void hideSpotLight(); } // 002CE84C

extern ButtonItemStockNrvUse sButtonItemStockNrvUse;
