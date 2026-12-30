#include "Item/KinokoPoisonFast.hpp"

#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/KinokoPoison.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

void KinokoPoisonFast::init(const al::ActorInitInfo& info)
{
    KinokoPoison::init(info);
    mMoveParam->setFast();
}

KinokoPoisonFast::KinokoPoisonFast(const sead::SafeString& name)
    : KinokoPoison(name)
{
}
