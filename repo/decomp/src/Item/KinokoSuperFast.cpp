#include "Item/KinokoSuperFast.hpp"

#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/KinokoSuper.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

void KinokoSuperFast::init(const al::ActorInitInfo& info)
{
    KinokoSuper::init(info);
    mMoveParam->setFast();
}

KinokoSuperFast::KinokoSuperFast(const sead::SafeString& name)
    : KinokoSuper(name)
{
}
