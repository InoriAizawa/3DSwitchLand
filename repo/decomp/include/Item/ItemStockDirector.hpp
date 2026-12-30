#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ButtonItemStock;
class CoinCharger;
class PlayerPuppet;
class WindowConfirm;
namespace al { class ActorInitInfo; }
namespace al { class LayoutInitInfo; }
namespace al { class WipeSimple; }

// 0x30 bytes
class ItemStockDirector : public al::NerveExecutor, public al::ISceneObj
{
public:
    ItemStockDirector(); // 0018AF28
    bool tryStockPlayerItem(const sead::Vector3f& trans); // 0018AA24
    bool tryStockItem(s32 item, const sead::Vector3f& trans); // 002259C8
    bool tryStockPatapataWing(const sead::Vector3f& trans, bool isPopUp); // 0018AA08
    void startStock(s32 item, const sead::Vector3f& trans, bool isPopUp); // 00255C70
    void validatePatapataWing(); // 0032C3E0
    void invalidateInput(); // 0015890C
    void validateInput(); // 001589EC
    void drawBottom(sead::Matrix34f* viewMtx); // 00158960
    void init(const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo); // 0018A894
    void exeStock(); // 0018AD74
    bool isStopStage(); // 00276DB8
    void update(); // 002775A4

    ButtonItemStock* mButton; // C
    CoinCharger* mCoinCharger; // 10
    sead::Vector3f mStockTrans; // 14
    WindowConfirm* mConfirmWindow; // 20
    al::WipeSimple* mWipeUpper; // 24
    al::WipeSimple* mWipeLower; // 28
    PlayerPuppet* mPuppet; // 2C
};
