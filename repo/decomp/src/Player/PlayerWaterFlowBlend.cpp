#include "Player/PlayerWaterFlowBlend.hpp"

#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "MapObj/WaterFlowChecker.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void rp::blendWaterFlow(sead::Vector3f* flow, WaterFlowChecker* flowKeeper, const sead::Vector3f& pos)
{
    sead::Vector3f vector3;
    sead::Vector3f addFlow;
    sead::Vector3f keptFlow;
    sead::Vector3f vector2;
    sead::Vector3f waterFlow;
    sead::Vector3f vector;
    rp::calcWaterFlow(&waterFlow, flowKeeper, pos);
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 keepRate = playerConst->getWaterFlowKeepRate();
    vector.setMul(*flow, keepRate);
    keptFlow = vector;
    vector2.setMul(waterFlow, 1.0f - keepRate);
    addFlow = vector2;
    vector3.setAdd(keptFlow, addFlow);
    *flow = vector3;
}

// Starts SquatStart unless an animation is running that already ends in a crouch.
bool rp::tryStartPlayerSquatAnim(IUsePlayerAnimator* animator)
{
    s32 string19[2];
    s32 string18[2];
    s32 string17[2];
    s32 string16[2];
    s32 string15[2];
    s32 string14[2];
    s32 string13[2];
    s32 string12[2];
    s32 string11[2];
    s32 string10[2];
    s32 string9[2];
    s32 string8[2];
    s32 string7[2];
    s32 string6[2];
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    bool isSquatAnim;
    s32 isStarted;
    new (((sead::SafeString*)string18)) sead::SafeString("Rolling");
    if (!animator->isAnim((*(sead::SafeString*)string18))) {
        new (((sead::SafeString*)string16)) sead::SafeString("RollingAir");
        if (!animator->isAnim((*(sead::SafeString*)string16))) {
            new (((sead::SafeString*)string15)) sead::SafeString("RollingAirShort");
            if (!animator->isAnim((*(sead::SafeString*)string15))) {
                new (((sead::SafeString*)string17)) sead::SafeString("RollingShort");
                if (!animator->isAnim((*(sead::SafeString*)string17))) {
                    new (((sead::SafeString*)string14)) sead::SafeString("RollingPropeller");
                    if (!animator->isAnim((*(sead::SafeString*)string14))) {
                        new (((sead::SafeString*)string13)) sead::SafeString("RollingShortPropeller");
                        if (!animator->isAnim((*(sead::SafeString*)string13))) {
                            new (((sead::SafeString*)string12)) sead::SafeString("JumpBack");
                            if (!animator->isAnim((*(sead::SafeString*)string12))) {
                                new (((sead::SafeString*)string11)) sead::SafeString("JumpBackHigh");
                                if (!animator->isAnim((*(sead::SafeString*)string11))) {
                                    new (((sead::SafeString*)string10)) sead::SafeString("SquatLand");
                                    if (!animator->isAnim((*(sead::SafeString*)string10))) {
                                        new (((sead::SafeString*)string9)) sead::SafeString("SquatWait");
                                        if (!animator->isAnim((*(sead::SafeString*)string9))) {
                                            new (((sead::SafeString*)string8)) sead::SafeString("SquatStart");
                                            if (!animator->isAnim((*(sead::SafeString*)string8))) {
                                                new (((sead::SafeString*)string7)) sead::SafeString("JumpBroad");
                                                if (!animator->isAnim((*(sead::SafeString*)string7))) {
                                                    new (((sead::SafeString*)string6)) sead::SafeString("TailAttackSquatAir");
                                                    if (!animator->isAnim((*(sead::SafeString*)string6))) {
                                                        new (((sead::SafeString*)string5)) sead::SafeString("TailAttackSquatGround");
                                                        if (!animator->isAnim((*(sead::SafeString*)string5))) {
                                                            new (((sead::SafeString*)string4)) sead::SafeString("JumpBackStart");
                                                            if (!animator->isAnim((*(sead::SafeString*)string4))) {
                                                                new (((sead::SafeString*)string3)) sead::SafeString("SquatWalk");
                                                                if (!animator->isAnim((*(sead::SafeString*)string3))) {
                                                                    new (((sead::SafeString*)string2)) sead::SafeString("TrampleJumpBack");
                                                                    if (!animator->isAnim((*(sead::SafeString*)string2))) {
                                                                        new (((sead::SafeString*)string)) sead::SafeString("WallHitLandSquat");
                                                                        isSquatAnim = animator->isAnim((*(sead::SafeString*)string));
                                                                        if (!isSquatAnim) goto LDB;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    isSquatAnim = true;
LDB:;
    if (isSquatAnim) {
        isStarted = 0;
    } else {
        new (((sead::SafeString*)string19)) sead::SafeString("SquatStart");
        animator->startAnim((*(sead::SafeString*)string19));
        isStarted = 1;
    }
    return isStarted;
}
