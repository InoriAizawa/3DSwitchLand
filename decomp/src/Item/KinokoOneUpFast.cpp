#include "Item/KinokoOneUpFast.hpp"

#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

KinokoOneUpFast::KinokoOneUpFast(const sead::SafeString& name)
    : KinokoOneUp(name)
{
    mClippingCenter = *&sead::Vector3f::zero;
}

void KinokoOneUpFast::init(const al::ActorInitInfo& info)
{
    KinokoOneUp::init(info);
    mMoveParam->setFast();
}
