#include "Layout/ButtonBack.hpp"
#include "Layout/GuideMiiPresent.hpp"
#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/GuideMiiPresentNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

GuideMiiPresent::GuideMiiPresent(const al::LayoutInitInfo& info, nw::gfx::TextureMapperSetupTable* miiData, const sead::Vector3f& targetTrans)
    : al::LayoutActor("\220\201\202\253\217\157\202\265Mii\203\101\203\103\203\122\203\223" /* 吹き出しMiiアイコン */)
{
    mMiiData = miiData;
    mTargetTrans = targetTrans;
    mOffset = *&sead::Vector3f::zero;
    mShowRate = 1.0f;
    al::initLayoutActor(this, info, "GuideMiiPresent", NULL);
    MiiTextureHolder* textureHolder = NULL;
    if (getMiiSystem()) {
        al::MiiSystem* miiSystem = getMiiSystem();
        if (miiSystem->mTextureHolder) {
            if (getMiiSystem()) {
                al::MiiSystem* miiSystem2 = getMiiSystem();
                textureHolder = miiSystem2->mTextureHolder;
            }
            textureHolder->add((cfl::StoreData*)miiData, 64, 64, 2, (s32)(s32)0xFF00FF00);
        }
    }
    initNerve(&sGuideMiiPresentNrvWait, 0);
    al::startLayoutAnim(this, "Fade");
    al::LayoutActor::appear();
}
