#include "Layout/GameCannonScope.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

GameCannonScope::GameCannonScope(const al::LayoutInitInfo& info)
    : al::LayoutActor("\221\345\226\103\217\306\217\200" /* 大砲照準 */)
{
    al::initLayoutActor(this, info, "GameCannonScope", NULL);
    al::LayoutActor::kill();
}
